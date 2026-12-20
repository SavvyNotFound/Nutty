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

layout (location = 0) out vec2 fPos;

void main()
{
    int idx = indices[gl_InstanceIndex][gl_VertexIndex];
    fPos = sqPos[idx];
    gl_Position = vec4(fPos, 0.0, 1.0);
}
