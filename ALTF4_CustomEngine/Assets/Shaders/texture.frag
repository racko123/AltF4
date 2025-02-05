#version 450 core

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		texture.frag
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu) | 50%
@co-author  Kok Rui Huang (ruihuang.kok@digipen.edu) | 50%
@brief    	This file contains the fragment shader for the textured objects
*/
//========================================================================================//

layout (location = 0) in vec2 vTexCoord;
layout (location = 1) in vec2 vPosition;
layout (location = 0) out vec4 fFragColor;

uniform sampler2D uTex2d;
uniform bool enablePostProcessing;
uniform bool enableLighting;

#define MAX_LIGHTS 20
vec4 ambientLightColor = vec4(0.1, 0.1, 0.1, 1.0);

uniform vec4 lightSourceColors[MAX_LIGHTS];
uniform vec4 lightSources[MAX_LIGHTS];
uniform int lightCount;

// Parameters for ambient occlusion and bloom
float radius = 3.0;
float highlightStrength = 0.2; 
float luminanceThreshold = 0.8;
float bloomStrength = 0.005;

void main()
{
    vec4 texColor = texture(uTex2d, vTexCoord);
    vec4 color = texColor;

    if (enablePostProcessing == true)
    {
        // Initialise values
        float ambientOcclusion = 0.0;
        vec4 bloom = vec4(0.0);
        
        // Sample around texel
        for (float x = -radius; x <= radius; x++) 
        {
            for (float y = -radius; y <= radius; y++) 
            {
                vec2 offset = vec2(x, y) / vec2(textureSize(uTex2d, 0));
                vec4 sampleColor = texture(uTex2d, vTexCoord + offset);
        
                // Accumulate ambient occlusion
                float luminance = dot(sampleColor.rgb, vec3(0.299, 0.587, 0.114));
                ambientOcclusion += luminance;
        
                // Accumulate bloom
                if (luminance > luminanceThreshold)
                {
                    bloom += sampleColor * luminance;
                }
            }
        }
        
        // Apply ambient occlusion
        float sampleCount = (2.0 * radius + 1.0) * (2.0 * radius + 1.0);
        color.rgb += highlightStrength * (ambientOcclusion / sampleCount - 0.5);
        
        // Apply bloom
        color.rgb += bloom.rgb * bloomStrength;
        
        // Clamp and set
        color.rgb = clamp(color.rgb, 0.0, 1.0);
    }
    
    if (enableLighting == true)
    { 
        float totalLight = 0.0;
        vec4 totalLightColor = vec4(0.0, 0.0, 0.0, 0.0);
        for (int i = 0; i < lightCount; i++) 
        {
            float dist = length(vPosition - lightSources[i].xy);

            if (dist < lightSources[i].z) 
            {
                float intensity = 1.0 - (dist / lightSources[i].z);
                intensity = intensity * intensity; // quadratic fall off
                totalLight += intensity * lightSources[i].w;
                totalLightColor += lightSourceColors[i] * intensity * lightSources[i].w;
            }
        }

        totalLight = clamp(totalLight, 0.0, 1.0);
        color = mix(texColor * ambientLightColor, texColor * totalLightColor, totalLight);
    }

    fFragColor = color;
}