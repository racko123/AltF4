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

//unsigned char constructor, meant for 0-255 byte range
Colour4D::Colour4D(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
	:	red_(r), green_(g), blue_(b), alpha_(a) {}

//float constructor, meant for 0.f-1.f range. converts the floats to the 0-255 byte range version.
Colour4D::Colour4D(float r, float g, float b, float a)
	:	red_(static_cast<unsigned char>(r * 255)),
		green_(static_cast<unsigned char>(g * 255)),
		blue_(static_cast<unsigned char>(b * 255)),
		alpha_(static_cast<unsigned char>(a * 255)) {}

//constructor for using the enum colours
Colour4D::Colour4D(PresetColour colour)
{
	switch (colour)
	{
		case COLOUR_BLACK:
			red_ = 0;
			green_ = 0;
			blue_ = 0;
			alpha_ = 255;
			break;

		case COLOUR_WHITE:
			red_ = 255;
			green_ = 255;
			blue_ = 255;
			alpha_ = 255;
			break;

		case COLOUR_RED:
			red_ = 255;
			green_ = 0;
			blue_ = 0;
			alpha_ = 255;
			break;

		case COLOUR_GREEN:
			red_ = 0;
			green_ = 255;
			blue_ = 0;
			alpha_ = 255;
			break;

		case COLOUR_BLUE:
			red_ = 0;
			green_ = 0;
			blue_ = 255;
			alpha_ = 255;
			break;

		case COLOUR_ORANGE:
			red_ = 255;
			green_ = 165;
			blue_ = 0;
			alpha_ = 255;
			break;

		case COLOUR_PURPLE:
			red_ = 128;
			green_ = 0;
			blue_ = 128;
			alpha_ = 255;
			break;

		//default colour is black
		default:
			red_ = 0;
			green_ = 0;
			blue_ = 0;
			alpha_ = 255;
			break;
	}
}