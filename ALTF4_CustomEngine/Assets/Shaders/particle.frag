#version 450 core

layout (location = 0) in vec2 vTexCoord;
layout (location = 0) out vec4 fFragColor;

uniform sampler2D uTex2d;
uniform float uTime;

uniform bool useTexture;
uniform int particleCount;
uniform int directions;
uniform float particleSize;
uniform vec3 particleColor;

vec3 drawParticles(vec2 uv, vec2 startPosition, vec2 direction, float time, float duration, int particleCount)
{
    vec3 color = vec3(0.0);

    float delta = 3.0 / (duration * float(particleCount));

    for (int x = 0; x < particleCount; ++x)
    {
        float offset = float(x) / float(particleCount);     
        vec2 particlePosition = startPosition + mod(offset + delta * time, 1.0) * direction;
    	float fade = (1.0 - 3 * dot(particlePosition - startPosition, particlePosition - startPosition));

        if (useTexture) 
        {
            color += mix(texture(uTex2d, particlePosition).xyz, vec3(0.0), smoothstep(0.0, particleSize, dot(uv - particlePosition, uv - particlePosition))) * fade;
   		}
        else
        {
            color += mix(particleColor, vec3(0.0), smoothstep(0.0, particleSize, dot(uv - particlePosition, uv - particlePosition))) * fade;
        }
    }
    
    return color;
}

void main()
{
    fFragColor = vec4(0.0);
    vec2 center = vec2(0.5, 0.5);

    for (int x = 0; x < directions; ++x)
    {
        float angle = 2.0 * 3.142 / directions * x;
        vec2 direction = vec2(cos(angle), sin(angle));
        float randomValue = mix(2.0, 5.0, fract(sin(dot(vec2(x, x) ,vec2(12.9898,78.233))) * 43758.5453));
        fFragColor += vec4(drawParticles(vTexCoord, center, direction, uTime, randomValue, particleCount / directions), 1.0);
    }

    fFragColor.xyz = clamp(fFragColor.xyz, 0.0, 1.0);
    float brightness = length(fFragColor.xyz);
    
    float threshold = 0.5;
    if (brightness < threshold) 
    {
        discard;
    }
}