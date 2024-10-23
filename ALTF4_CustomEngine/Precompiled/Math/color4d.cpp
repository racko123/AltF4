/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       color4d.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the implementation of the color4D class.
\log        26/09/24 - Created file
            29/09/24 - Added clamping of values
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "color4d.hpp"

//===================//
//  DEFINITION
//===================//

//This function is a constructor that uses float values, meant for 0.f-1.f range
//'a' has default value of 1.f, means if value not provided then it will automatically be set to 1.f
Color4D::Color4D(float r, float g, float b, float a)
    :   red(std::clamp(r, 0.f, 1.f)),
        green(std::clamp(g, 0.f, 1.f)),
        blue(std::clamp(b, 0.f, 1.f)),
        alpha(std::clamp(a, 0.f, 1.f)) {}

//This function is a constructor that uses unsigned char values, meant for 0-255 byte range. converts the bytes to the 0.f-1.f float version.
//'a' has default value of 255, means if value not provided then it will automatically be set to 255
Color4D::Color4D(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    :   red(std::clamp(static_cast<float>(r) / 255.f, 0.f, 1.f)),
        green(std::clamp(static_cast<float>(g) / 255.f, 0.f, 1.f)),
        blue(std::clamp(static_cast<float>(b) / 255.f, 0.f, 1.f)),
        alpha(std::clamp(static_cast<float>(a) / 255.f, 0.f, 1.f)) {}

//This function is a constructor that takes a Presetcolor as a parameter
Color4D::Color4D(PresetColor color)
{
	switch (color)
	{
        case PresetColor::COLOR_BLACK:
            red = 0.f;
            green = 0.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColor::COLOR_WHITE:
            red = 1.f;
            green = 1.f;
            blue = 1.f;
            alpha = 1.f;
            break;

        case PresetColor::COLOR_RED:
            red = 1.f;
            green = 0.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColor::COLOR_GREEN:
            red = 0.f;
            green = 1.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColor::COLOR_BLUE:
            red = 0.f;
            green = 0.f;
            blue = 1.f;
            alpha = 1.f;
            break;

        case PresetColor::COLOR_ORANGE:
            red = 1.f;
            green = 165.f / 255.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColor::COLOR_PURPLE:
            red = 128.f / 255.f;
            green = 0.f;
            blue = 128.f / 255.f;
            alpha = 1.f;
            break;

		//default color is black
        default:
            red = 0.f;
            green = 0.f;
            blue = 0.f;
            alpha = 1.f;
            break;
	}
}

Color4D::operator glm::vec4() const
{
    return glm::vec4(red, green, blue, alpha);
}

Color4D::operator float* () 
{
    return &red; 
}