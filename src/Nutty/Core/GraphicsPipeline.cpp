#include "GraphicsPipeline.h"

#include <iterator>

namespace Nutty {

    GraphicsPipeline::GraphicsPipeline(
            VkDevice device,
            Ref<Window> window,
            VkRenderPass renderPass,
            VkShaderModule vs,
            VkShaderModule fs,
            const Mesh* mesh = NULL,
            uint32_t numberOfSwapchainImages = 0
    )
    {
        m_Device = device;

        if (mesh)
        {
            CreateDescriptorSets(mesh, numberOfSwapchainImages);
        }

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
        };

        if (mesh && mesh->VertexBuffer.Buffer)
        {
            layoutInfo.setLayoutCount = 1;
            layoutInfo.pSetLayouts = &m_DescriptorSetLayout;
        }
        else
        {
            layoutInfo.setLayoutCount = 0;
            layoutInfo.pSetLayouts = NULL;
        }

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
        // std::vector<VkDescriptorSet> m_DescriptorSets;
        // VkDescriptorSetLayout m_DescriptorSetLayout = NULL;
        vkDestroyDescriptorSetLayout(m_Device, m_DescriptorSetLayout, NULL);
        NUTTY_INFO("Succesfully destroyed descriptor set layout");
        // VkDescriptorPool m_DescriptorPool = NULL;
        vkDestroyDescriptorPool(m_Device, m_DescriptorPool, NULL);
        NUTTY_INFO("Succesfully destroyed descriptor pool");

        vkDestroyPipelineLayout(m_Device, m_PipelineLayout, NULL);
        NUTTY_INFO("Succesfully destroyed graphics pipeline layout");
        vkDestroyPipeline(m_Device, m_Pipeline, NULL);
        NUTTY_INFO("Succesfully destroyed graphics pipeline");
    }

    void GraphicsPipeline::CreateDescriptorSets(const Mesh* mesh, uint32_t numberOfSwapchainImages)
    {
        CreateDescriptorPool(numberOfSwapchainImages);
        CreateDescriptorSetLayout();
        AllocateDescriptorSets(numberOfSwapchainImages);
        UpdateDescriptorSets(mesh, numberOfSwapchainImages);
    }

    void GraphicsPipeline::CreateDescriptorPool(uint32_t numberOfSwapchainImages)
    {
        VkDescriptorPoolSize descriptorPoolSize = {
            .type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
            .descriptorCount = numberOfSwapchainImages
        };

        VkDescriptorPoolCreateInfo descriptorPoolCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
            .flags = 0,
            // .flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET, or sth to be able to alloc / dealloc them
            .maxSets = numberOfSwapchainImages,
            .poolSizeCount = 1,
            .pPoolSizes = &descriptorPoolSize
        };

        chk(vkCreateDescriptorPool(m_Device, &descriptorPoolCreateInfo, NULL, &m_DescriptorPool),
                "vkCreateDescriptorPool");
        NUTTY_INFO("Succesfully created descriptor pool");
    }

    void GraphicsPipeline::CreateDescriptorSetLayout()
    {
        std::vector<VkDescriptorSetLayoutBinding> layoutBindings;

        VkDescriptorSetLayoutBinding vertexShaderLayoutBinding_VB = {
            .binding = 0, // must match with them shaderss
            .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
            .descriptorCount = 1,
            .stageFlags = VK_SHADER_STAGE_VERTEX_BIT,
        };

        layoutBindings.push_back(vertexShaderLayoutBinding_VB);

        VkDescriptorSetLayoutCreateInfo descSetLayoutCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
            .pNext = NULL,
            .flags = 0, // reserved, must be 0
            .bindingCount = (uint32_t)layoutBindings.size(),
            .pBindings = layoutBindings.data()
        };

        chk(vkCreateDescriptorSetLayout(m_Device, &descSetLayoutCreateInfo, NULL, &m_DescriptorSetLayout),
                "vkCreateDescriptorSetLayout");
        NUTTY_INFO("Succesfully created descriptor set layout");
    }

    void GraphicsPipeline::AllocateDescriptorSets(uint32_t numberOfSwapchainImages)
    {
        std::vector<VkDescriptorSetLayout> layouts(numberOfSwapchainImages, m_DescriptorSetLayout);

        VkDescriptorSetAllocateInfo allocateInfo = {
            .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
            .pNext = NULL,
            .descriptorPool = m_DescriptorPool,
            .descriptorSetCount = numberOfSwapchainImages,
            .pSetLayouts = layouts.data()
        };

        m_DescriptorSets.resize(numberOfSwapchainImages);

        chk(vkAllocateDescriptorSets(m_Device, &allocateInfo, m_DescriptorSets.data()),
                "vkAllocateDescriptorSets");
        NUTTY_INFO("Succesfully allocated descriptor sets");
    }

    void GraphicsPipeline::UpdateDescriptorSets(const Mesh* mesh, uint32_t numberOfSwapchainImages)
    {
        VkDescriptorBufferInfo bufferInfo_VB = {
            .buffer = mesh->VertexBuffer.Buffer,
            .offset = 0,
            .range = mesh->VertexBufferSize // (Can also be VK_WHOLE_SIZE or sth)
        };

        std::vector<VkWriteDescriptorSet> writeDescriptorSet;

        for (size_t i = 0; i < numberOfSwapchainImages; i++)
        {
            writeDescriptorSet.push_back(
                VkWriteDescriptorSet {
                    .sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                    .dstSet = m_DescriptorSets[i],
                    .dstBinding = 0,
                    .dstArrayElement = 0,
                    .descriptorCount = 1,
                    .descriptorType = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
                    .pBufferInfo = &bufferInfo_VB
                }
            );
        }

        vkUpdateDescriptorSets(m_Device, (uint32_t)writeDescriptorSet.size(), writeDescriptorSet.data(), 0, NULL);
    }

    void GraphicsPipeline::Bind(VkCommandBuffer cmdBuff, uint32_t imageIndex)
    {
        vkCmdBindPipeline(cmdBuff, VK_PIPELINE_BIND_POINT_GRAPHICS, m_Pipeline);

        if (m_DescriptorSets.size() > 0)
        {
            vkCmdBindDescriptorSets(cmdBuff, VK_PIPELINE_BIND_POINT_GRAPHICS, m_PipelineLayout,
                    0,                              // first set
                    1,                              // descriptor set count
                    &m_DescriptorSets[imageIndex],  // 
                    0,                              // dynamic offset count     // not in use ig
                    NULL                            // pDynamicOffsets          // not in use ig
            );
        }
    }

}
