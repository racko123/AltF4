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
    :   red_(r), green_(g), blue_(b), alpha_(a) {}

//unsigned char constructor, meant for 0-255 byte range. converts the bytes to the 0.f-1.f version.
//'a' has default value of 255, means if value not provided then it will automatically be set to 255
Colour4D::Colour4D(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    :   red_(static_cast<float>(r) / 255.f),
        green_(static_cast<float>(g) / 255.f),
        blue_(static_cast<float>(b) / 255.f),
        alpha_(static_cast<float>(a) / 255.f) {}

//constructor for using the enum colours
Colour4D::Colour4D(PresetColour colour)
{
	switch (colour)
	{
        case COLOUR_BLACK:
            red_ = 0.f;
            green_ = 0.f;
            blue_ = 0.f;
            alpha_ = 1.f;
            break;

        case COLOUR_WHITE:
            red_ = 1.f;
            green_ = 1.f;
            blue_ = 1.f;
            alpha_ = 1.f;
            break;

        case COLOUR_RED:
            red_ = 1.f;
            green_ = 0.f;
            blue_ = 0.f;
            alpha_ = 1.f;
            break;

        case COLOUR_GREEN:
            red_ = 0.f;
            green_ = 1.f;
            blue_ = 0.f;
            alpha_ = 1.f;
            break;

        case COLOUR_BLUE:
            red_ = 0.f;
            green_ = 0.f;
            blue_ = 1.f;
            alpha_ = 1.f;
            break;

        case COLOUR_ORANGE:
            red_ = 1.f;
            green_ = 165.f / 255.f;
            blue_ = 0.f;
            alpha_ = 1.f;
            break;

        case COLOUR_PURPLE:
            red_ = 128.f / 255.f;
            green_ = 0.f;
            blue_ = 128.f / 255.f;
            alpha_ = 1.f;
            break;

		//default colour is black
        default:
            red_ = 0.f;
            green_ = 0.f;
            blue_ = 0.f;
            alpha_ = 1.f;
            break;
	}
}