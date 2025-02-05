#version 450 core

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		color.frag
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
@brief    	This file contains the fragment shader for colored objects
*/
//========================================================================================//

layout (location = 0) out vec4 fFragColor;

uniform vec4 uColor; // Uniform color value

void main()
{
    fFragColor = uColor;
}