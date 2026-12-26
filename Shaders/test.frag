#version 460

layout (location = 0) out vec4 gColor;

layout (location = 0) in vec3 fPos;
layout (location = 1) in vec2 fTexUV;

void main()
{
    gColor = vec4(0.15, 0.35, 0.25, 1);
    // gColor = vec4(fTexUV, 0, 1);
}
