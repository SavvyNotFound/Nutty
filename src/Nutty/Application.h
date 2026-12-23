#pragma once

#include "Core/Core.h"
#include "Core/Window.h"
#include "Core/nQueue.h"
#include "Core/GraphicsPipeline.h"

namespace Nutty {

    struct ApplicationSpecification
    {
        std::string Name = "Nutty Application";
        WindowSpecification WindowSpec;

        bool Verbose = false;
    };

    class Application
    {
        public:
            Application(ApplicationSpecification spec);
            ~Application();

            void Run();
            void Rename(const std::string& name);

            inline static Application& Get() { return *s_Instance; }
            Ref<Core> GetCore() { return m_Core; }
            Ref<Window> GetWindow() { return m_Window; }
        private:
            void Init();

            void CreateCommandBuffers();
            void RecordCommandBuffers();
            void CreateShaders();
            void CreatePipeline();

            void RenderScene();

            void SetVerbose(bool verbose);
        private:
            ApplicationSpecification m_Specification;
            bool m_Running = false;

            Ref<Core> m_Core;
            Ref<nQueue> m_Queue;

            int m_NumberOfImages = 0;
            std::vector<VkCommandBuffer> m_CommandBuffers;

            VkRenderPass m_RenderPass;
            std::vector<VkFramebuffer> m_Framebuffers;

            VkShaderModule m_VS;
            VkShaderModule m_FS;

            Ref<GraphicsPipeline> m_Pipeline;

            Ref<Window> m_Window;

            static Application* s_Instance;
    };

}
