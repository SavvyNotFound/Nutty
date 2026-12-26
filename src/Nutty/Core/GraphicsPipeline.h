#pragma once

#include "Nutty/Core/Util.h"
#include "Nutty/Core/Window.h"

#include "Nutty/Scene/Mesh.h"

namespace Nutty {

    class GraphicsPipeline
    {
        public:
            GraphicsPipeline(
                    VkDevice device,
                    Ref<Window> window,
                    VkRenderPass renderPass,
                    VkShaderModule vs,
                    VkShaderModule fs,
                    const Mesh* mesh,
                    uint32_t numberOfSwapchainImages
            );
            ~GraphicsPipeline();

            void Bind(VkCommandBuffer cmdBuff, uint32_t imageIndex);
        private:
            void CreateDescriptorSets(const Mesh* mesh, uint32_t numberOfSwapchainImages);

            void CreateDescriptorPool(uint32_t numberOfSwapchainImages);
            void CreateDescriptorSetLayout();
            void AllocateDescriptorSets(uint32_t numberOfSwapchainImages);
            void UpdateDescriptorSets(const Mesh* mesh, uint32_t numberOfSwapchainImages);
        private:
            VkDevice m_Device = NULL;
            VkPipeline m_Pipeline = NULL;
            VkPipelineLayout m_PipelineLayout = NULL;

            VkDescriptorPool m_DescriptorPool = NULL;
            VkDescriptorSetLayout m_DescriptorSetLayout = NULL;
            std::vector<VkDescriptorSet> m_DescriptorSets;
    };

}
