#version 460

layout (location = 0) out vec4 gColor;

layout (location = 0) in vec4 fColor;

void main()
{
    gColor = fColor;
}
