#pragma once
#include "unity.h"
struct TexStats{ int textures=0; uint64_t in=0,out=0,pixels=0; };
// re-encodes the PC textures of one serialized file (and its .resS files) as ASTC, in place
void convertTextures(SFile& s,std::map<std::string,Bytes>& ress,float quality,int threads,TexStats& st);
