#pragma once

#include <Nutty/Nutty.h>

class Application
{
    public:
        Application();
        ~Application();

        void Init(const char* pAppName);
        void RenderScene();
    private:
        Nutty::Core m_Core;
};
