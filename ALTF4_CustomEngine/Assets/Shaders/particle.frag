#version 450 core

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		particle.frag
@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
@brief    	This file contains the fragment shader for the particle system
*/
//========================================================================================//

layout (location = 0) in vec2 vCoord;
layout (location = 0) out vec4 fFragColor;

// uniforms
uniform float uTime;

uniform int emissionType;
uniform int particleCount;
uniform int directions;
uniform float particleSize;
uniform vec4 particleColor;
uniform float threshold;
uniform float speed;
uniform vec2 textureSize;

float pixelSize = 5;

vec3 drawParticles(vec2 uv, vec2 startPosition, vec2 direction, float time, float duration, float speed, int particleCount, float fadeAmount)
{
    vec3 color = vec3(0.0);

    float delta = 3.0 * speed / duration;

    for (int x = 0; x < particleCount; ++x)
    {
        float offset = float(x) * speed / float(particleCount);     
        vec2 particlePosition = startPosition + mod(offset + delta * time, 1.0) * direction;
    	float fade = (1.0 - fadeAmount * dot(particlePosition - startPosition, particlePosition - startPosition));

        color += mix(particleColor.xyz, vec3(0.0), smoothstep(0.0, particleSize, dot(uv - particlePosition, uv - particlePosition))) * fade;
    }
    
    return color;
}

void main()
{
    fFragColor = vec4(0.0);

    // Snap fragment coordinates to pixel grid
    float normalisedPixelSize = pixelSize / textureSize.x;
    vec2 uv = floor(vCoord.xy / normalisedPixelSize) * normalisedPixelSize;

    if (emissionType == 0)
    {
        for (int x = 0; x < directions; ++x)
        {
            int count = int(ceil(float(particleCount) * (x + 1) / float(directions))) - int(ceil(float(particleCount) * x / float(directions)));
            
            if (count > 0)
            {
                float angle = 2.0 * 3.142 / directions * x;
                vec2 direction = vec2(cos(angle), sin(angle));
                vec2 position = vec2(0.0);
                float randomValue = mix(2.0, 5.0, fract(sin(dot(vec2(x, x) ,vec2(12.9898,78.233))) * 43758.5453));
                fFragColor += vec4(drawParticles(uv, position, direction, uTime, randomValue, speed, count, 5.0), 1.0);
            }
        }
    }
    else if (emissionType == 1)
    {
        for (int x = 0; x < directions; ++x)
        {
            int count = int(ceil(float(particleCount) * (x + 1) / float(directions))) - int(ceil(float(particleCount) * x / float(directions)));
            
            if (count > 0)
            {
                float angle = 2.0 * 3.142 / directions * x;
                vec2 direction = vec2(cos(angle), sin(angle));
                vec2 position = vec2(0.0);
                float randomValue = mix(2.0, 5.0, fract(sin(dot(vec2(x, x) ,vec2(12.9898,78.233))) * 43758.5453));
                fFragColor += vec4(drawParticles(uv, position, direction, -uTime, randomValue, speed, count, 5.0), 1.0);
            }
        }
    }
    else
    {
        for (int x = 0; x < directions; ++x)
        {
            int count = int(ceil(float(particleCount) * (x + 1) / float(directions))) - int(ceil(float(particleCount) * x / float(directions)));
            
            if (count > 0)
            {
                vec2 direction = vec2(1.0, 0.0);
                vec2 position = vec2(-0.5, -0.5 + x * (1.0 / directions));
                float randomValue = mix(2.0, 5.0, fract(sin(dot(vec2(x, x) ,vec2(12.9898,78.233))) * 43758.5453));
                fFragColor += vec4(drawParticles(uv, position, direction, uTime, randomValue, speed, count, 1.0), 1.0);
            }
        }
    }

    fFragColor.xyz = clamp(fFragColor.xyz, 0.0, 1.0);
    fFragColor.a = particleColor.a;

    float brightness = length(fFragColor.xyz);  
    
    if (brightness < threshold) 
    {
        discard;
    }
}