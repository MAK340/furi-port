#pragma once
#include "shader.h"
#include "tex.h"
struct ConvStats{ int shaders=0,programs=0; TexStats tex; double tLoad=0,tShader=0,tTex=0,tSave=0; std::vector<std::string> notes; };
// one PC level/asset bundle -> Android bundle
void convertBundle(const std::string& in,const std::string& out,float quality,int threads,ConvStats& st);
// the loose start-up files next to Furi.exe's data -> outDir; settings blobs (player, build, graphics) come from the app
void convertStartup(const std::string& dataDir,const std::string& settingsDir,const std::string& outDir,int threads);
