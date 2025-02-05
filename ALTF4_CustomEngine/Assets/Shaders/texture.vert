#version 450 core

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		texture.frag
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu) | 50%
@co-author  Kok Rui Huang (ruihuang.kok@digipen.edu) | 50%
@brief    	This file contains the vertex shader for the textured objects
*/
//========================================================================================//

layout (location = 0) in vec2 aVertexPosition;	// Vertex position
layout (location = 1) in vec2 aTexCoord;	    // Texture coordinates
layout (location = 2) in mat3 instanceMatrix; 	// Instance transformation matrix

layout (location = 0) out vec2 vTexCoord;	    // Texture coordinates to fragment shader
layout (location = 1) out vec2 vVertexPosition;	// Vertex position to fragment shader

void main()
{
    // Transform the vertex position from model space to NDC space
    vec3 worldPosition = instanceMatrix * vec3(aVertexPosition, 1.0);
    gl_Position = vec4(worldPosition.xy, 0.0, 1.0);

    vTexCoord = aTexCoord;
    vVertexPosition = worldPosition.xy;
}