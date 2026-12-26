#pragma once

#include "Nutty/Core/Core.h"
#include "Nutty/Core/Window.h"
#include "Nutty/Core/nQueue.h"
#include "Nutty/Core/GraphicsPipeline.h"

#include "Nutty/Scene/Mesh.h"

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
            void CreateVertexBuffers();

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
            Mesh m_Mesh;

            static Application* s_Instance;
    };

}
