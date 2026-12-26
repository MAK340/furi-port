#include "convert.h"
#include <jni.h>
#include <new>
static std::string S(JNIEnv* e,jstring j){ const char* c=e->GetStringUTFChars(j,nullptr); std::string r(c); e->ReleaseStringUTFChars(j,c); return r; }
extern "C" JNIEXPORT jstring JNICALL Java_io_github_mak340_furi_Conv_bundle(JNIEnv* e,jclass,jstring a,jstring b,jfloat q,jint t){ try{ ConvStats s; convertBundle(S(e,a),S(e,b),q,t,s); std::string n="ok"; for(auto& x:s.notes) n+="\n"+x; return e->NewStringUTF(n.c_str()); }catch(const std::bad_alloc&){ return e->NewStringUTF("error out of memory"); }catch(const std::exception& x){ return e->NewStringUTF((std::string("error ")+x.what()).c_str()); } }
extern "C" JNIEXPORT jstring JNICALL Java_io_github_mak340_furi_Conv_startup(JNIEnv* e,jclass,jstring a,jstring b,jstring c,jint t){ try{ convertStartup(S(e,a),S(e,b),S(e,c),t); return e->NewStringUTF("ok"); }catch(const std::exception& x){ return e->NewStringUTF((std::string("error ")+x.what()).c_str()); } }
