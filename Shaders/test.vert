#version 460

vec2 sqPos[4] = vec2[4](
    vec2(-1.0,-1.0),
    vec2( 1.0,-1.0),
    vec2( 1.0, 1.0),
    vec2(-1.0, 1.0)
);

const int indices[2][3] = int[2][3](
    int[3](0, 1, 2),
    int[3](2, 3, 0)
);

struct VertexData
{
    float x, y, z;
    float u, v;
};

layout (binding = 0) readonly buffer Vertices {
    VertexData data[];
} aVertices;

layout (location = 0) out vec3 fPos;
layout (location = 1) out vec2 fTexUV;

void main()
{
    // int idx = indices[gl_InstanceIndex][gl_VertexIndex];
    // fPos = sqPos[idx];
    // gl_Position = vec4(fPos, 0.0, 1.0);
    VertexData vertex = aVertices.data[gl_VertexIndex];

    vec3 pos = vec3(vertex.x, vertex.y, vertex.z);
    vec2 uv = vec2(vertex.u, vertex.v);

    fPos = pos;
    fTexUV = uv;

    gl_Position = vec4(pos, 1.0);
}
