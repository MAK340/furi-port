// loads the player's game code (plain .dll files) into the interpreter before Unity looks for scripts
#include "CommonDef.h"
#include "metadata/Assembly.h"
#include "vm/Exception.h"
#include "utils/Exception.h"
#include "il2cpp-api.h"
#include "vm/Assembly.h"
#include "vm/Class.h"
#include "vm/Image.h"
#include "vm/Runtime.h"
#include "vm/String.h"
#include "utils/StringUtils.h"
#include <jni.h>
#include <cstdlib>
#include <android/log.h>
#include <string>
#include <vector>
#include <cstdio>
#include <ctime>
#define FLOG(...) __android_log_print(ANDROID_LOG_INFO,"FURIBOOT",__VA_ARGS__)
namespace hybridclr {
 static bool ReadAll(const std::string& p,std::vector<char>& b){ FILE* f=fopen(p.c_str(),"rb"); if(!f) return false; fseek(f,0,SEEK_END); long n=ftell(f); fseek(f,0,SEEK_SET); b.resize(n); size_t k=fread(b.data(),1,n,f); fclose(f); return (long)k==n; }
 static double Now(){ timespec t; clock_gettime(CLOCK_MONOTONIC,&t); return t.tv_sec*1000.0+t.tv_nsec/1e6; }
 void FuriBootLoad(){
  if(getenv("FURI_TOOL")) return; const char* cd=getenv("FURI_CODE"); char pkg[256]={0}; FILE* c=fopen("/proc/self/cmdline","rb"); if(!c) return; fread(pkg,1,255,c); fclose(c); for(char* q=pkg;*q;++q) if(*q==':'){*q=0;break;}
  std::string dir=std::string("/sdcard/Android/data/")+pkg+"/files/code/"; if(cd) dir=std::string(cd)+"/"; std::vector<char> b; double t0=Now();
  if(!ReadAll(dir+"order.txt",b)){ FLOG("no game code in %s",dir.c_str()); return; }
  std::string list(b.begin(),b.end()); size_t i=0; int n=0;
  while(i<list.size()){ size_t e=list.find('\n',i); if(e==std::string::npos) e=list.size(); std::string s=list.substr(i,e-i); i=e+1; if(s.size()<3) continue; bool aot=s[0]=='*'; if(aot) s=s.substr(1);
   if(!ReadAll(s[0]=='/'?s:dir+s,b)){ FLOG("missing %s",s.c_str()); continue; }
   try{ if(aot){ int r=(int)metadata::Assembly::LoadMetadataForAOTAssembly(b.data(),(uint32_t)b.size(),metadata::HomologousImageMode::SUPERSET); if(r) FLOG("aot %s -> %d",s.c_str(),r); }
    else { FLOG("load %s",s.c_str()); metadata::Assembly::LoadFromBytes(b.data(),b.size(),nullptr,0); } n++; }
   catch(const Il2CppExceptionWrapper& x){ FLOG("FAILED %s: %s",s.c_str(),il2cpp::utils::Exception::FormatException(x.ex).c_str()); } }
  FLOG("%d files in %.0f ms",n,Now()-t0); }
}

// Lets the launcher run FuriTool (engine-free C#) without starting Unity. Always call from the same thread.
extern "C" JNIEXPORT jstring JNICALL Java_io_github_mak340_furi_Native_run(JNIEnv* env,jclass,jstring jdata,jstring jcmd,jstring jarg){
 auto S=[&](jstring j){ const char* c=env->GetStringUTFChars(j,nullptr); std::string r(c); env->ReleaseStringUTFChars(j,c); return r; };
 static bool up=false; std::string d=S(jdata),cmd=S(jcmd),arg=S(jarg),out;
 if(!up){ setenv("FURI_TOOL","1",1); il2cpp_set_data_dir(d.c_str()); il2cpp_set_config_dir((d+"/etc").c_str()); if(!il2cpp_init("furitool")) return env->NewStringUTF("error runtime init"); up=true; }
 try{ const Il2CppAssembly* a=il2cpp::vm::Assembly::Load("FuriTool"); if(!a) return env->NewStringUTF("error no FuriTool");
  Il2CppClass* k=il2cpp::vm::Class::FromName(il2cpp::vm::Assembly::GetImage(a),"","FuriTool"); const MethodInfo* m=k?il2cpp::vm::Class::GetMethodFromName(k,"Run",2):nullptr; if(!m) return env->NewStringUTF("error no Run");
  void* p[2]={il2cpp::vm::String::New(cmd.c_str()),il2cpp::vm::String::New(arg.c_str())}; Il2CppException* ex=nullptr; Il2CppObject* r=il2cpp::vm::Runtime::Invoke(m,nullptr,p,&ex);
  if(ex) out="error "+il2cpp::utils::Exception::FormatException(ex); else { Il2CppString* q=(Il2CppString*)r; out=q?il2cpp::utils::StringUtils::Utf16ToUtf8(il2cpp::utils::StringUtils::GetChars(q),il2cpp::utils::StringUtils::GetLength(q)):""; }
 }catch(const Il2CppExceptionWrapper& x){ out="error "+il2cpp::utils::Exception::FormatException(x.ex); }
 return env->NewStringUTF(out.c_str()); }
