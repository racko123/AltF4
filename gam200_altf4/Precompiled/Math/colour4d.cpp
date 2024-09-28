/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       colour4d.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the Colour4D struct.
\log        26/09/24 - Created file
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

//float constructor, meant for 0.f-1.f range.
//'a' has default value of 1.f, means if value not provided then it will automatically be set to 1.f
Colour4D::Colour4D(float r, float g, float b, float a)
    :   red(r), green(g), blue(b), alpha(a) {}

//unsigned char constructor, meant for 0-255 byte range. converts the bytes to the 0.f-1.f version.
//'a' has default value of 255, means if value not provided then it will automatically be set to 255
Colour4D::Colour4D(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    :   red(static_cast<float>(r) / 255.f),
        green(static_cast<float>(g) / 255.f),
        blue(static_cast<float>(b) / 255.f),
        alpha(static_cast<float>(a) / 255.f) {}

//constructor for using the enum colours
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