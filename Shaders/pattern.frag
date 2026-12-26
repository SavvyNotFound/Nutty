#version 460

layout (location = 0) out vec4 gColor;

layout (location = 0) in vec2 fPos;

const vec2 resolution = vec2(1080, 720);

vec3 palette(float t)
{
    vec3 a = vec3(0.5, 0.5, 0.5);
    vec3 b = vec3(0.5, 0.5, 0.5);
    vec3 c = vec3(1.0, 1.0, 1.0);
    vec3 d = vec3(0.263, 0.417, 0.553);

    return a + b * cos(6.28318*(c*t*d));
}

void main()
{
    vec2 uv = vec2(gl_FragCoord.x / resolution.x, 1.0 - (gl_FragCoord.y / resolution.y)) * 2.0 - 1.0;
    vec2 uv0 = uv;
    vec3 finalColor = vec3(0.0);
    float randomNum = 609.6956522;

    for (float i = 0.0; i < 2.0; i++)
    {
        uv *= 1.25;
        uv = fract(uv);
        uv -= 0.5;

        float d = (length(uv) / 2.0) * exp(-length(uv0));

        vec3 col = palette(length(uv0) * 0.4 + i * 0.4 + randomNum * 0.4);

        d = sin(d * 26.0 + randomNum) / 26.0;
        d = abs(d);

        d = pow(0.01 / d, 2);

        finalColor += col * d;
    }

    gColor = vec4(finalColor, 1.0);
}
