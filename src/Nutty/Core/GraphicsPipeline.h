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
                    Mesh* mesh,
                    uint32_t imageCount
            );
            ~GraphicsPipeline();

            void Bind(VkCommandBuffer cmdBuff);
        private:
            VkDevice m_Device = NULL;
            VkPipeline m_Pipeline = NULL;
            VkPipelineLayout m_PipelineLayout = NULL;
    };

}
