#pragma once

#include "Log.h"
#include "Util.h"

#include <glslang/Include/glslang_c_interface.h>
#include <glslang/Public/resource_limits_c.h>

#include <vector>

namespace Nutty {

    VkShaderModule CreateShaderModuleFromBinary(VkDevice& device, const char* fileName);
    VkShaderModule CreateShaderModuleFromText(VkDevice& device, const char* fileName);

    struct Shader
    {
        std::vector<uint32_t> SPIRV;
        VkShaderModule ShaderModule = NULL;

        void Initialiaze(glslang_program_t* program);
    };

}
