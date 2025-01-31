#version 450 core

layout (location = 0) in vec2 vTexCoord;
layout (location = 0) out vec4 fFragColor;

uniform sampler2D uTex2d;
uniform bool enablePostProcessing;

// Parameters for ambient occlusion and bloom
float radius = 3.0;
float highlightStrength = 0.2; 
float luminanceThreshold = 0.7;
float bloomStrength = 0.01;

void main()
{
    if (enablePostProcessing == false)
    {
        fFragColor = texture(uTex2d, vTexCoord);
    }
    else
    {
        vec4 color = texture(uTex2d, vTexCoord);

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
        fFragColor = color;
    }
}