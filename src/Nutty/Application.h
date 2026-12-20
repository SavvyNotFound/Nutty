#pragma once

#include "Nutty/Nutty.h"

struct GLFWwindow;

class Application
{
    public:
        Application();
        ~Application();

        void Init(const char* pAppName, Nutty::Ref<Nutty::Window> window);
        void Verbose(bool verbose);
        void RenderScene();
    private:
        void CreateCommandBuffers();
        void RecordCommandBuffers();
        void CreateShaders();
        void CreatePipeline();
    private:
        Nutty::Core m_Core;
        Nutty::Ref<Nutty::nQueue> m_Queue;

        int m_NumberOfImages = 0;
        std::vector<VkCommandBuffer> m_CommandBuffers;

        VkRenderPass m_RenderPass;
        std::vector<VkFramebuffer> m_Framebuffers;

        VkShaderModule m_VS;
        VkShaderModule m_FS;

        Nutty::Ref<Nutty::GraphicsPipeline> m_Pipeline;
        // TODO: Clean up
        Nutty::Ref<Nutty::Window> m_Window;
};
