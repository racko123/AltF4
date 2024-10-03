/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       colour4d.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the implementation of the Colour4D class.
\log        26/09/24 - Created file
            29/09/24 - Added clamping of values
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "colour4d.hpp"

//===================//
//  DEFINITION
//===================//

//This function is a constructor that uses float values, meant for 0.f-1.f range
//'a' has default value of 1.f, means if value not provided then it will automatically be set to 1.f
Colour4D::Colour4D(float r, float g, float b, float a)
    :   red(std::clamp(r, 0.f, 1.f)),
        green(std::clamp(g, 0.f, 1.f)),
        blue(std::clamp(b, 0.f, 1.f)),
        alpha(std::clamp(a, 0.f, 1.f)) {}

//This function is a constructor that uses unsigned char values, meant for 0-255 byte range. converts the bytes to the 0.f-1.f float version.
//'a' has default value of 255, means if value not provided then it will automatically be set to 255
Colour4D::Colour4D(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    :   red(std::clamp(static_cast<float>(r) / 255.f, 0.f, 1.f)),
        green(std::clamp(static_cast<float>(g) / 255.f, 0.f, 1.f)),
        blue(std::clamp(static_cast<float>(b) / 255.f, 0.f, 1.f)),
        alpha(std::clamp(static_cast<float>(a) / 255.f, 0.f, 1.f)) {}

//This function is a constructor that takes a PresetColour as a parameter
Colour4D::Colour4D(PresetColour colour)
{
	switch (colour)
	{
        case PresetColour::COLOUR_BLACK:
            red = 0.f;
            green = 0.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColour::COLOUR_WHITE:
            red = 1.f;
            green = 1.f;
            blue = 1.f;
            alpha = 1.f;
            break;

        case PresetColour::COLOUR_RED:
            red = 1.f;
            green = 0.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColour::COLOUR_GREEN:
            red = 0.f;
            green = 1.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColour::COLOUR_BLUE:
            red = 0.f;
            green = 0.f;
            blue = 1.f;
            alpha = 1.f;
            break;

        case PresetColour::COLOUR_ORANGE:
            red = 1.f;
            green = 165.f / 255.f;
            blue = 0.f;
            alpha = 1.f;
            break;

        case PresetColour::COLOUR_PURPLE:
            red = 128.f / 255.f;
            green = 0.f;
            blue = 128.f / 255.f;
            alpha = 1.f;
            break;

		//default colour is black
        default:
            red = 0.f;
            green = 0.f;
            blue = 0.f;
            alpha = 1.f;
            break;
	}
}