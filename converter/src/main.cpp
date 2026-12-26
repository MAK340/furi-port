#include "convert.h"
#include <cstdio>
#include <cstdlib>
int main(int n,char** a){ if(n==5&&!strcmp(a[1],"startup")) try{ convertStartup(a[2],a[3],a[4],8); puts("ok"); return 0; }catch(const std::exception& e){ printf("FAILED %s\n",e.what()); return 1; } if(n<5){ puts("furiconv in out threads quality"); return 2; } try{ ConvStats s; convertBundle(a[1],a[2],atof(a[4]),atoi(a[3]),s); printf("shaders %d programs %d textures %d  %.1f->%.1f MB  %.1f Mpix | load %.1f tex %.1f shader %.1f save %.1f s\n",s.shaders,s.programs,s.tex.textures,s.tex.in/1e6,s.tex.out/1e6,s.tex.pixels/1e6,s.tLoad,s.tTex,s.tShader,s.tSave); for(auto& x:s.notes) printf("NOTE %s\n",x.substr(0,200).c_str()); return 0; }catch(const std::exception& e){ printf("FAILED %s\n",e.what()); return 1; } }
