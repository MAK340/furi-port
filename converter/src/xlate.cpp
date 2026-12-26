// Direct3D shader bytecode -> SPIR-V (vkd3d-shader) -> GLSL ES 3.00 (SPIRV-Cross)
#include "xlate.h"
#include "spirv_glsl.hpp"
#include "spirv_cross_util.hpp"
#include "spirv_parser.hpp"
extern "C" {
#include <vkd3d_shader.h>
}
using namespace spirv_cross;
std::string dxbc_to_glsl(const void* code,size_t size){
 vkd3d_shader_compile_info ci={}; vkd3d_shader_code out={}; char* msg=nullptr; ci.type=VKD3D_SHADER_STRUCTURE_TYPE_COMPILE_INFO; ci.source.code=code; ci.source.size=size; ci.source_type=VKD3D_SHADER_SOURCE_DXBC_TPF; ci.target_type=VKD3D_SHADER_TARGET_SPIRV_BINARY; ci.log_level=VKD3D_SHADER_LOG_NONE;
 int r=vkd3d_shader_compile(&ci,&out,&msg); if(msg) vkd3d_shader_free_messages(msg); if(r<0) throw std::runtime_error("vkd3d "+std::to_string(r));
 std::vector<uint32_t> sp((const uint32_t*)out.code,(const uint32_t*)out.code+out.size/4); vkd3d_shader_free_shader_code(&out);
 Parser p(std::move(sp)); p.parse(); CompilerGLSL c(std::move(p.get_parsed_ir())); auto o=c.get_common_options(); o.version=300; o.es=true; c.set_common_options(o);
 uint32_t s=c.build_dummy_sampler_for_combined_images(); if(s){ c.set_decoration(s,spv::DecorationDescriptorSet,0); c.set_decoration(s,spv::DecorationBinding,0); }
 c.get_shader_resources(); c.build_combined_image_samplers(); spirv_cross_util::inherit_combined_sampler_bindings(c);
 for(auto& m:c.get_combined_image_samplers()) c.set_name(m.combined_id,"SPIRV_Cross_Combined"+c.get_name(m.image_id)+c.get_name(m.sampler_id));
 return c.compile(); }
