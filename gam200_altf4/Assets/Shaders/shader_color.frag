#version 450 core

layout (location = 0) out vec4 fFragColor;

uniform vec4 uColor; // Uniform color value

void main()
{
    fFragColor = uColor;
}