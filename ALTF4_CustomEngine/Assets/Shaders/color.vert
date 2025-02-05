#version 450 core

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		color.vert
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
@brief    	This file contains the vertex shader for colored objects
*/
//========================================================================================//

layout (location = 0) in vec2 aVertexPosition;

uniform mat3 uModel_to_NDC;

void main()
{
    gl_Position = vec4(vec2(uModel_to_NDC * vec3(aVertexPosition, 1.0)), 0.0, 1.0);
}