#include "convert.h"
#include <chrono>
using namespace std;
static double now(){ return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count(); }
static bool ends(const string& s,const char* e){ size_t n=strlen(e); return s.size()>=n&&s.compare(s.size()-n,n,e)==0; }
void convertBundle(const string& in,const string& out,float q,int th,ConvStats& st){ double t=now(); auto lap=[&](double& a){ double n=now(); a+=n-t; t=n; }; Bundle b; b.load(in); lap(st.tLoad); map<string,Bytes> ress; for(auto& f:b.files) if(ends(f.name,".resS")) ress[f.name].swap(f.data);
 for(auto& f:b.files){ if(ends(f.name,".resS")||ends(f.name,".resource")) continue; SFile s; s.b.swap(f.data); s.parse(); if(q>=0) convertTextures(s,ress,q,th,st.tex); lap(st.tTex);
  for(auto& o:s.objs) if(o.cls==48){ size_t p=s.data+o.start; V v=readV(*s.tree[o.type],s.b,p); if(p!=s.data+o.start+o.size) throw runtime_error("shader size"); ShaderReport r; if(convertShader(v,r,th)){ o.neu.reset(new Bytes); writeV(v,*o.neu); } for(auto& e:r.errors) st.notes.push_back(r.name+": "+e); st.shaders++; st.programs+=r.programs; }
  s.platform=13; f.data=s.build(); lap(st.tShader); }
 for(auto& f:b.files) if(ends(f.name,".resS")) f.data.swap(ress[f.name]); b.save(out,th); lap(st.tSave); }
// A PC build leaves the slot for Android's video shader empty. The engine files of the app hold that shader: point the slot at it.
static void videoShader(SFile& s,const Obj& o){ static const char k[]="\x19\0\0\0Hidden/VideoDecodeAndroid"; size_t a=s.data+o.start,q=s.b.find(k,a,sizeof k-1); if(q==string::npos||q<a+12||q>a+o.size) return; int32_t file=2; int64_t id=16003; memcpy(&s.b[q-12],&file,4); memcpy(&s.b[q-8],&id,8); }
void convertStartup(const string& in,const string& set,const string& out,int th){
 // these files carry no type trees: borrow the Shader layout from one of the player's own bundles
 shared_ptr<TNode> sh; { Bundle b; b.load(in+"/StreamingAssets/aa/StandaloneWindows64/tgbgrass_assets_all.bundle"); for(auto& f:b.files){ if(ends(f.name,".resS")) continue; SFile s; s.b.swap(f.data); s.parse(); for(size_t i=0;i<s.cls.size();i++) if(s.cls[i]==48) sh=s.tree[i]; } } if(!sh) throw runtime_error("no shader layout");
 for(const char* n:{"globalgamemanagers","globalgamemanagers.assets","level0","sharedassets0.assets","resources.assets"}){ SFile s; s.b=readFile(in+"/"+n); s.parse(); for(auto& o:s.objs){ const char* blob=strcmp(n,"globalgamemanagers")?nullptr:o.cls==129?"player.bin":o.cls==141?"build.bin":o.cls==30?"graphics.bin":nullptr; if(blob) o.neu.reset(new Bytes(readFile(set+"/"+blob))); else if(o.cls==94) videoShader(s,o); else if(o.cls==48){ size_t p=s.data+o.start; V v=readV(*sh,s.b,p); if(p!=s.data+o.start+o.size) throw runtime_error(string("shader size in ")+n); ShaderReport r; if(convertShader(v,r,th)){ o.neu.reset(new Bytes); writeV(v,*o.neu); } } } s.platform=13; writeFile(out+"/"+n,s.build()); }
 for(const char* n:{"level0.resS","resources.assets.resS","RuntimeInitializeOnLoads.json"}) writeFile(out+"/"+n,readFile(in+"/"+n)); }
