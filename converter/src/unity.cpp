#include "unity.h"
#include "strtab.h"
#include <algorithm>
#include <atomic>
#include <functional>
#include <thread>
#include <cstdio>
extern "C" {
#include "lz4.h"
}
using namespace std;
static uint32_t be4(const char* p){ auto q=(const uint8_t*)p; return q[0]<<24|q[1]<<16|q[2]<<8|q[3]; } static uint64_t be8(const char* p){ return (uint64_t)be4(p)<<32|be4(p+4); }
static void pb4(Bytes& o,uint32_t v){ for(int i=3;i>=0;i--) o+=(char)(v>>(8*i)); } static void pb8(Bytes& o,uint64_t v){ pb4(o,v>>32); pb4(o,(uint32_t)v); }
template<class T> static T le(const Bytes& b,size_t p){ if(p+sizeof(T)>b.size()) throw runtime_error("read past end"); T v; memcpy(&v,b.data()+p,sizeof v); return v; }
Bytes readFile(const string& p){ FILE* f=fopen(p.c_str(),"rb"); if(!f) throw runtime_error("cannot open "+p); fseeko(f,0,SEEK_END); auto n=ftello(f); fseeko(f,0,SEEK_SET); Bytes b((size_t)n,0); size_t k=fread(&b[0],1,b.size(),f); fclose(f); if(k!=b.size()) throw runtime_error("short read "+p); return b; }
void writeFile(const string& p,const Bytes& b){ string t=p+".tmp"; FILE* f=fopen(t.c_str(),"wb"); if(!f) throw runtime_error("cannot write "+p); size_t k=fwrite(b.data(),1,b.size(),f); if(fclose(f)||k!=b.size()){ remove(t.c_str()); throw runtime_error("disk full? "+p); } if(rename(t.c_str(),p.c_str())) throw runtime_error("rename "+p); }
Bytes lz4d(const char* s,size_t n,size_t out){ Bytes o(out,0); if(LZ4_decompress_safe(s,&o[0],(int)n,(int)out)!=(int)out) throw runtime_error("bad lz4"); return o; }
Bytes lz4c(const Bytes& s){ Bytes o(LZ4_compressBound((int)s.size()),0); int k=LZ4_compress_default(s.data(),&o[0],(int)s.size(),(int)o.size()); o.resize(k); return o; }
static void al(size_t& p){ p=(p+3)&~size_t(3); }
// ---- objects ----
V readV(const TNode& n,const Bytes& b,size_t& p){ V v; v.n=&n; bool a=n.meta&0x4000;
 if(n.kids.size()==1&&n.kids[0].type=="Array"){ const TNode& A=n.kids[0]; const TNode& T=A.kids[1]; uint32_t c=le<uint32_t>(b,p); p+=4; if(T.size==1&&T.kids.empty()){ if(p+c>b.size()) throw runtime_error("array past end"); v.raw.assign(b,p,c); p+=c; } else { v.kids.reserve(c); for(uint32_t i=0;i<c;i++) v.kids.push_back(readV(T,b,p)); } if(A.meta&0x4000) a=true; }
 else if(n.kids.empty()){ if(p+n.size>b.size()) throw runtime_error("field past end"); v.raw.assign(b,p,n.size); p+=n.size; }
 else { v.kids.reserve(n.kids.size()); for(auto& k:n.kids) v.kids.push_back(readV(k,b,p)); }
 if(a) al(p); return v; }
void writeV(const V& v,Bytes& o){ const TNode& n=*v.n; bool a=n.meta&0x4000;
 if(n.kids.size()==1&&n.kids[0].type=="Array"){ const TNode& T=n.kids[0].kids[1]; bool by=T.size==1&&T.kids.empty(); uint32_t c=by?v.raw.size():v.kids.size(); o.append((char*)&c,4); if(by) o+=v.raw; else for(auto& k:v.kids) writeV(k,o); if(n.kids[0].meta&0x4000) a=true; }
 else if(n.kids.empty()) o+=v.raw; else for(auto& k:v.kids) writeV(k,o);
 if(a) while(o.size()&3) o+='\0'; }
// ---- serialized file (format 22) ----
void SFile::parse(){ if(b.size()<64||be4(&b[8])!=22) throw runtime_error("unexpected file format"); data=be8(&b[32]); size_t p=48; while(b[p]) p++; p++; platformAt=p; platform=le<int>(b,p); p+=4; bool tt=b[p++]; int nt=le<int>(b,p); p+=4;
 for(int i=0;i<nt;i++){ int c=le<int>(b,p); p+=4; p+=1; int16_t si=le<int16_t>(b,p); p+=2; (void)si; if(c==114) p+=16; p+=16; cls.push_back(c); shared_ptr<TNode> root;
  if(tt){ int nn=le<int>(b,p),sb=le<int>(b,p+4); p+=8; size_t N=p,S=p+32*(size_t)nn; bool want=c==48||c==28||c==43||c==89||c==117||c==187||c==188; if(want){ auto str=[&](uint32_t o)->string{ return o&0x80000000u?string(commonString(o&0x7fffffff)):string(b.c_str()+S+o); };
     struct R{ static TNode mk(const Bytes& b,size_t N,int nn,int& i,const function<string(uint32_t)>& str){ size_t q=N+32*(size_t)i; int lv=(uint8_t)b[q+2]; TNode t; t.type=str(le<uint32_t>(b,q+4)); t.name=str(le<uint32_t>(b,q+8)); t.size=le<int>(b,q+12); t.meta=le<uint32_t>(b,q+20); i++; while(i<nn&&(uint8_t)b[N+32*(size_t)i+2]>lv) t.kids.push_back(mk(b,N,nn,i,str)); return t; } };
     int k=0; root=make_shared<TNode>(R::mk(b,N,nn,k,str)); }
   p=S+sb; int nd=le<int>(b,p); p+=4+4*(size_t)nd; }
  tree.push_back(root); }
 int no=le<int>(b,p); p+=4; for(int i=0;i<no;i++){ al(p); Obj o; o.entry=p; o.id=le<int64_t>(b,p); o.start=le<uint64_t>(b,p+8); o.size=le<uint32_t>(b,p+16); o.type=le<int>(b,p+20); o.cls=cls.at(o.type); p+=24; objs.push_back(move(o)); } }
Bytes SFile::build(){ Bytes o(b,0,data); vector<Obj*> v; for(auto& x:objs) v.push_back(&x); stable_sort(v.begin(),v.end(),[](Obj* x,Obj* y){ return x->start<y->start; });
 for(Obj* x:v){ while(o.size()&7) o+='\0'; uint64_t st=o.size()-data; uint32_t sz=x->neu?x->neu->size():x->size; if(x->neu) o+=*x->neu; else o.append(b,data+x->start,x->size); memcpy(&o[x->entry+8],&st,8); memcpy(&o[x->entry+16],&sz,4); }
 memcpy(&o[platformAt],&platform,4); Bytes h; pb8(h,o.size()); memcpy(&o[24],h.data(),8); return o; }
// ---- UnityFS ----
static size_t rd(FILE* f,void* p,size_t n){ return fread(p,1,n,f); }
void Bundle::load(const string& path){ FILE* f=fopen(path.c_str(),"rb"); if(!f) throw runtime_error("cannot open "+path); unique_ptr<FILE,int(*)(FILE*)> own(f,fclose); Bytes h(4096,0); h.resize(rd(f,&h[0],4096)); if(h.size()<64||h.compare(0,8,Bytes("UnityFS\0",8))) throw runtime_error("not a Unity bundle: "+path); size_t p=8; uint32_t ver=be4(&h[p]); p+=4; while(h.at(p)) p++; p++; while(h.at(p)) p++; p++; head.assign(h,0,p); uint32_t ci=be4(&h[p+8]),ui=be4(&h[p+12]); flags=be4(&h[p+16]); p+=20; if(ver>=7) p=(p+15)&~size_t(15);
 auto un=[&](const Bytes& s,size_t u,int t)->Bytes{ if(t==0) return s; if(t==2||t==3) return lz4d(s.data(),s.size(),u); throw runtime_error("compression "+to_string(t)); }; auto get=[&](size_t n){ Bytes b(n,0); if(n&&rd(f,&b[0],n)!=n) throw runtime_error("truncated "+path); return b; };
 bool end=flags&0x80; if(end){ if(fseeko(f,-(off_t)ci,SEEK_END)) throw runtime_error("seek"); } else fseeko(f,p,SEEK_SET); Bytes in=un(get(ci),ui,flags&63); size_t d=end?p:p+ci; if(flags&0x200) d=(d+15)&~size_t(15); fseeko(f,d,SEEK_SET);
 size_t q=16; uint32_t nb=be4(&in[q]); q+=4; size_t bq=q; q+=10*(size_t)nb; uint32_t nn=be4(&in[q]); q+=4; vector<uint64_t> of; for(uint32_t i=0;i<nn;i++){ FNode n; of.push_back(be8(&in[q])); n.data.resize(be8(&in[q+8])); n.flags=be4(&in[q+16]); q+=20; n.name=in.c_str()+q; q+=n.name.size()+1; files.push_back(move(n)); }
 uint64_t pos=0; for(uint32_t i=0;i<nb;i++){ uint32_t u=be4(&in[bq]),c=be4(&in[bq+4]); int t=((uint8_t)in[bq+8]<<8|(uint8_t)in[bq+9])&63; bq+=10; Bytes b=un(get(c),u,t); for(size_t k=0;k<files.size();k++){ uint64_t a=max(pos,of[k]),e=min(pos+u,of[k]+files[k].data.size()); if(a<e) memcpy(&files[k].data[a-of[k]],&b[a-pos],e-a); } pos+=u; } }
// streams the blocks out; the block list is stored plain so its size is known up front
void Bundle::save(const string& path,int threads){ const size_t B=131072; uint64_t tot=0; for(auto& f:files) tot+=f.data.size(); size_t nb=(tot+B-1)/B; Bytes nodes; pb4(nodes,files.size()); uint64_t o=0; for(auto& f:files){ pb8(nodes,o); pb8(nodes,f.data.size()); pb4(nodes,f.flags); nodes+=f.name; nodes+='\0'; o+=f.data.size(); } uint32_t is=20+10*nb+nodes.size(); uint32_t fl=flags&~0xBFu; Bytes h=head; h.append(20,'\0'); size_t hp=head.size(); if(be4(&head[8])>=7) while(h.size()&15) h+='\0'; size_t ip=h.size(); h.append(is,'\0'); if(fl&0x200) while(h.size()&15) h+='\0';
 string tmp=path+".tmp"; FILE* f=fopen(tmp.c_str(),"wb"); if(!f) throw runtime_error("cannot write "+path); bool ok=fwrite(h.data(),1,h.size(),f)==h.size(); Bytes blocks; uint64_t body=0; size_t fi=0,fo=0; const size_t G=32;
 for(size_t b0=0;b0<nb&&ok;b0+=G){ size_t n=min(G,nb-b0); vector<Bytes> in(n),out(n); for(auto& x:in) while(x.size()<B&&fi<files.size()){ size_t k=min(B-x.size(),files[fi].data.size()-fo); x.append(files[fi].data,fo,k); fo+=k; if(fo==files[fi].data.size()){ Bytes().swap(files[fi].data); fi++; fo=0; } } atomic<size_t> nx{0}; auto w=[&]{ for(size_t i;(i=nx++)<n;) out[i]=lz4c(in[i]); }; vector<thread> t; for(int i=1;i<threads&&i<(int)n;i++) t.emplace_back(w); w(); for(auto& x:t) x.join(); for(size_t i=0;i<n;i++){ bool z=out[i].size()<in[i].size(); const Bytes& c=z?out[i]:in[i]; pb4(blocks,in[i].size()); pb4(blocks,c.size()); blocks+='\0'; blocks+=(char)(z?3:0); ok=ok&&fwrite(c.data(),1,c.size(),f)==c.size(); body+=c.size(); } }
 Bytes s; pb8(s,h.size()+body); pb4(s,is); pb4(s,is); pb4(s,fl); memcpy(&h[hp],s.data(),20); Bytes in(16,'\0'); pb4(in,nb); in+=blocks; in+=nodes; if(in.size()!=is) ok=false; else memcpy(&h[ip],in.data(),is); fseeko(f,0,SEEK_SET); ok=ok&&fwrite(h.data(),1,h.size(),f)==h.size(); if(fclose(f)) ok=false; if(!ok){ remove(tmp.c_str()); throw runtime_error("disk full? "+path); } if(rename(tmp.c_str(),path.c_str())) throw runtime_error("rename "+path); }
