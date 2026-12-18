#include "Shader.h"

namespace Nutty {

    static glslang_stage_t ShaderStageFromFilename(const char* fileName);
    static bool CompileShader(VkDevice& device, glslang_stage_t stage, const char* data, Shader& shaderModule);
    static void PrintShaderSource(const char* source);


    VkShaderModule CreateShaderModuleFromBinary(VkDevice& device, const char* fileName)
    {
        int codeSize = 0;
        char* shaderCode = ReadBinaryFile(fileName, &codeSize);

        VkShaderModuleCreateInfo shaderCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
            .codeSize = (size_t)codeSize,
            .pCode = (const uint32_t*)shaderCode
        };

        VkShaderModule shaderModule;
        chk(vkCreateShaderModule(device, &shaderCreateInfo, NULL, &shaderModule),
                "Failed to compile shader from binary: {}", fileName);
        NUTTY_INFO("Succesfully created shader from binary: {}", fileName);
        free(shaderCode);

        return shaderModule;
    }

    VkShaderModule CreateShaderModuleFromText(VkDevice& device, const char* fileName)
    {
        std::string source;
        NUTTY_ASSERT(ReadFile(fileName, source), "Failed to read from file {}", fileName);

        Shader shaderModule;

        glslang_stage_t shaderStage = ShaderStageFromFilename(fileName);
        VkShaderModule returnShader = NULL;

        glslang_initialize_process();

        NUTTY_ASSERT(CompileShader(device, shaderStage, source.c_str(), shaderModule),
                "Failed to create shader module from text: {}", fileName);
        NUTTY_INFO("Succesfully compiled \"{}\"", fileName);

        returnShader = shaderModule.ShaderModule;
        std::string binaryFileName = std::string(fileName) + ".spv";
        WriteBinaryFile(binaryFileName.c_str(), shaderModule.SPIRV.data(), (int)shaderModule.SPIRV.size() * sizeof(uint32_t));

        glslang_finalize_process();

        return returnShader;
    }


    // SHADER STRUCT STUFF
    void Shader::Initialiaze(glslang_program_t* program)
    {
        size_t programSize = glslang_program_SPIRV_get_size(program);
        SPIRV.resize(programSize);
        glslang_program_SPIRV_get(program, SPIRV.data());
    }


    // HELPER STUFF
    static glslang_stage_t ShaderStageFromFilename(const char* fileName)
    {
        std::string s(fileName);

        if (s.ends_with(".vert"))
            return GLSLANG_STAGE_VERTEX;

        if (s.ends_with(".frag"))
            return GLSLANG_STAGE_FRAGMENT;

        if (s.ends_with(".geom"))
            return GLSLANG_STAGE_GEOMETRY;

        if (s.ends_with(".comp"))
            return GLSLANG_STAGE_COMPUTE;

        if (s.ends_with(".tesc"))
            return GLSLANG_STAGE_TESSCONTROL;

        if (s.ends_with(".tese"))
            return GLSLANG_STAGE_TESSEVALUATION;

        NUTTY_CRITICAL("Shader stage is evaluated from file extension");
        NUTTY_CRITICAL("Available stages:");
        NUTTY_CRITICAL("1. Vertex: .vert");
        NUTTY_CRITICAL("2. Fragment: .frag");
        NUTTY_CRITICAL("3. Geometric: .geom");
        NUTTY_CRITICAL("4. Tess control: .tesc");
        NUTTY_CRITICAL("5. Tess evaluation: .tese");
        NUTTY_ASSERT(false, "Unknown shader stage in '{}'", fileName);
        return GLSLANG_STAGE_TASK;
    }

    static bool CompileShader(VkDevice& device, glslang_stage_t stage, const char* data, Shader& shader)
    {
        glslang_input_t input = {
            .language = GLSLANG_SOURCE_GLSL,
            .stage = stage,
            .client = GLSLANG_CLIENT_VULKAN,
            .client_version = GLSLANG_TARGET_VULKAN_1_1,
            .target_language = GLSLANG_TARGET_SPV,
            .target_language_version = GLSLANG_TARGET_SPV_1_3,
            .code = data,
            .default_version = 100,
            .default_profile = GLSLANG_NO_PROFILE,
            .force_default_version_and_profile = false,
            .forward_compatible = false,
            .messages = GLSLANG_MSG_DEFAULT_BIT,
            .resource = glslang_default_resource()
        };

        glslang_shader_t* sShader = glslang_shader_create(&input);
        
        if (!glslang_shader_preprocess(sShader, &input))
        {
            NUTTY_ERROR("GLSL Pre-Processing failed");
            NUTTY_ERROR("{}\n", glslang_shader_get_info_log(sShader));
            NUTTY_ERROR("{}\n", glslang_shader_get_info_debug_log(sShader));
            PrintShaderSource(input.code);
            NUTTY_ASSERT(false, "GLSL Pre-Processing failed");
        }

        if (!glslang_shader_parse(sShader, &input))
        {
            NUTTY_ERROR("GLSL Parsing failed");
            NUTTY_ERROR("{}\n", glslang_shader_get_info_log(sShader));
            NUTTY_ERROR("{}\n", glslang_shader_get_info_debug_log(sShader));
            PrintShaderSource(glslang_shader_get_preprocessed_code(sShader));
            NUTTY_ASSERT(false, "GLSL Parsing failed");
        }

        glslang_program_t* program = glslang_program_create();
        glslang_program_add_shader(program, sShader);

        if (!glslang_program_link(program, GLSLANG_MSG_SPV_RULES_BIT | GLSLANG_MSG_VULKAN_RULES_BIT))
        {
            NUTTY_ERROR("GLSL Linking Failed");
            NUTTY_ERROR("{}\n", glslang_program_get_info_log(program));
            NUTTY_ERROR("{}\n", glslang_program_get_info_debug_log(program));
            return 0;
        }

        glslang_program_SPIRV_generate(program, stage);

        shader.Initialiaze(program);

        const char* spirvMessages = glslang_program_SPIRV_get_messages(program);
        if (spirvMessages)
            NUTTY_INFO("SPIR-V Messages: {}", spirvMessages);

        VkShaderModuleCreateInfo shaderCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
            .codeSize = shader.SPIRV.size() * sizeof(uint32_t),
            .pCode = (const uint32_t*)shader.SPIRV.data()
        };

        chk(vkCreateShaderModule(device, &shaderCreateInfo, NULL, &shader.ShaderModule),
                "Failed to create shader module");

        glslang_program_delete(program);
        glslang_shader_delete(sShader);

        return (shader.SPIRV.size() > 0);
    }

    static void PrintShaderSource(const char* source)
    {
        NUTTY_TRACE("{}", source);
    }
}
