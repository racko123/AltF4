#version 450 core

//file	    text.frag
//author    Ang Jing Ting (a.jingting/digipen.edu)
//brief     This file contains the fragment shader for the text objects

in vec2 TexCoords;
out vec4 color;

uniform sampler2D text;
uniform vec4 textColor;

void main()
{    
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);
    color = textColor * sampled;
}  