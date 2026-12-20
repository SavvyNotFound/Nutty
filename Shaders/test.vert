#version 460

vec2 Pos[3] = vec2[3](
    vec2( 0.7,  0.7),
    vec2(-0.7,  0.7),
    vec2(-0.0, -0.7)
);

vec4 Color[3] = vec4[3](
    vec4(1.0, 0.0, 0.0, 1.0),
    vec4(0.0, 1.0, 0.0, 1.0),
    vec4(0.0, 0.0, 1.0, 1.0)
);

layout (location = 0) out vec4 fColor;

void main()
{
    gl_Position = vec4(Pos[gl_VertexIndex], 0.0, 1.0);
    fColor = Color[gl_VertexIndex];
}
