#version 450 core

/*
@file	text.vert
@author Ang Jing Ting (a.jingting@digipen.edu)
@brief  This file contains the vertex shader for the text objects
*/

layout (location = 0) in vec4 vertex; // <vec2 pos, vec2 tex>
out vec2 TexCoords;

void main()
{
    gl_Position = vec4(vertex.xy, 0.0, 1.0);
    TexCoords = vertex.zw;
}