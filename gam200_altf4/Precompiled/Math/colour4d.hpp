/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       colour4d.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file declares the PresetColour enum class, which defines a set of
			predefined colors, and the Colour4D struct, which represents a color with four
			components (RGBA).
\log        26/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COLOUR4D__
#define __COLOUR4D__

//===================//
//  HEADERS
//===================//
#include <algorithm> //for clamping of values

//===================//
//  DECLARATION
//===================//

enum class PresetColour : char
{
	COLOUR_BLACK,
	COLOUR_WHITE,
	COLOUR_RED,
	COLOUR_GREEN,
	COLOUR_BLUE,
	COLOUR_ORANGE,
	COLOUR_PURPLE
};

struct Colour4D
{
	//This function is a constructor that uses float values, meant for 0.f-1.f range
	//'a' has default value of 1.f, means if value not provided then it will automatically be set to 1.f
	Colour4D(float r, float g, float b, float a = 1.f);

	//This function is a constructor that uses unsigned char values, meant for 0-255 byte range
	//'a' has default value of 255, means if value not provided then it will automatically be set to 255
	Colour4D(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255);

	//This function is a constructor that takes a PresetColour as a parameter
	Colour4D(PresetColour colour);
	
	//data members
	unsigned char red;		//red
	unsigned char green;	//green
	unsigned char blue;		//blue
	unsigned char alpha;	//alpha (opacity)
};

#endif __COLOUR4D__