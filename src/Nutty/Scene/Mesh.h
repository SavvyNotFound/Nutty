#pragma once

#include <glm/glm.hpp>
#include <glm/ext.hpp>

#include "Nutty/Core/nMemory.h"

namespace Nutty {

    struct Vertex
    {
        glm::vec3 Position;
        glm::vec2 TexCoords;

        Vertex(const glm::vec3& pos, const glm::vec2& texCoord);
    };

    struct Mesh
    {
        BufferAndMemory VertexBuffer;
        size_t VertexBufferSize;

        void Destroy(VkDevice device)
        {
            VertexBuffer.Destroy(device);
        }
    };

}
