#include "GraphicsPipeline.h"

#include <iterator>

namespace Nutty {

    GraphicsPipeline::GraphicsPipeline(
            VkDevice device,
            Ref<Window> window,
            VkRenderPass renderPass,
            VkShaderModule vs,
            VkShaderModule fs,
            Mesh* mesh = NULL,
            uint32_t imageCount = 0
    )
    {
        m_Device = device;

        VkPipelineShaderStageCreateInfo shaderStageCreateInfo[2] = {
            {
                .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                .stage = VK_SHADER_STAGE_VERTEX_BIT,
                .module = vs,
                .pName = "main" // Entrypoint in the shader
            },
            {
                .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
                .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
                .module = fs,
                .pName = "main"
            }
        };

        VkPipelineVertexInputStateCreateInfo vertexInputInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO
        };

        VkPipelineInputAssemblyStateCreateInfo pipelineInputAssmCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
            .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
            .primitiveRestartEnable = VK_FALSE
        };

        VkViewport viewPort = {
            .x = 0.0f,
            .y = 0.0f,
            .width = (float)window->Size().x,
            .height = (float)window->Size().y,
            .minDepth = 0.0f,
            .maxDepth = 1.0f
        };

        VkRect2D scissor = {
            .offset = {
                .x = 0,
                .y = 0
            },
            .extent = {
                .width = (uint32_t)window->Size().x,
                .height = (uint32_t)window->Size().y,
            }
        };

        VkPipelineViewportStateCreateInfo viewportCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
            .viewportCount = 1,
            .pViewports = &viewPort,
            .scissorCount = 1,
            .pScissors = &scissor
        };

        VkPipelineRasterizationStateCreateInfo rasterizationCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
            .polygonMode = VK_POLYGON_MODE_FILL,
            .cullMode = VK_CULL_MODE_NONE,
            .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
            .lineWidth = 1.0f
        };

        VkPipelineMultisampleStateCreateInfo pipelineMultiSampleCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
            .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
            .sampleShadingEnable = VK_FALSE,
            .minSampleShading = 1.0f
        };

        VkPipelineColorBlendAttachmentState blendAttachState = {
            .blendEnable = VK_FALSE,
            .colorWriteMask = VK_COLOR_COMPONENT_R_BIT |
                            VK_COLOR_COMPONENT_G_BIT |
                            VK_COLOR_COMPONENT_B_BIT |
                            VK_COLOR_COMPONENT_A_BIT
        };

        VkPipelineColorBlendStateCreateInfo blendCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
            .logicOpEnable = VK_FALSE,
            .logicOp = VK_LOGIC_OP_COPY,
            .attachmentCount = 1,
            .pAttachments = &blendAttachState
        };

        VkPipelineLayoutCreateInfo layoutInfo = {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
            .setLayoutCount = 0,
            .pSetLayouts = NULL
        };

        chk(vkCreatePipelineLayout(m_Device, &layoutInfo, NULL, &m_PipelineLayout),
                "vkCreatePipelineLayout error");
        NUTTY_INFO("Created pipeline layout");

        VkGraphicsPipelineCreateInfo pipelineInfo = {
            .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
            .stageCount = std::size(shaderStageCreateInfo),
            .pStages = &shaderStageCreateInfo[0],
            .pVertexInputState = &vertexInputInfo,
            .pInputAssemblyState = &pipelineInputAssmCreateInfo,
            .pViewportState = &viewportCreateInfo,
            .pRasterizationState = &rasterizationCreateInfo,
            .pMultisampleState = &pipelineMultiSampleCreateInfo,
            .pColorBlendState = &blendCreateInfo,
            .layout = m_PipelineLayout,
            .renderPass = renderPass,
            .subpass = 0,
            .basePipelineHandle = VK_NULL_HANDLE,
            .basePipelineIndex = -1
        };

        chk(vkCreateGraphicsPipelines(m_Device, VK_NULL_HANDLE, 1, &pipelineInfo, NULL, &m_Pipeline),
                "vkCreateGraphicsPipelines error");
        NUTTY_INFO("Created graphics pipeline");
    }

    GraphicsPipeline::~GraphicsPipeline()
    {
        vkDestroyPipelineLayout(m_Device, m_PipelineLayout, NULL);
        NUTTY_INFO("Succesfully destroyed graphics pipeline layout");
        vkDestroyPipeline(m_Device, m_Pipeline, NULL);
        NUTTY_INFO("Succesfully destroyed graphics pipeline");
    }

    void GraphicsPipeline::Bind(VkCommandBuffer cmdBuff)
    {
        vkCmdBindPipeline(cmdBuff, VK_PIPELINE_BIND_POINT_GRAPHICS, m_Pipeline);
    }

}
