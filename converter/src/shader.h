#pragma once
#include "unity.h"
#include <atomic>
struct ShaderReport{ std::string name; int programs=0,variants=0,dropped=0; std::vector<std::string> errors; };
// converts one Shader object from Direct3D 11 to OpenGL ES 3; false if it has no D3D11 code
bool convertShader(V& t,ShaderReport& r,int threads);
