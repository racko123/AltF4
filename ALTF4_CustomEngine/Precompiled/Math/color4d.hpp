/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       color4d.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file declares the Presetcolor enum class, which defines a set of
			predefined colors, and the color4D struct, which represents a color with four
			components (RGBA).
\log        26/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COLOR4D__
#define __COLOR4D__

//===================//
//  HEADERS
//===================//

#include <algorithm> //for clamping of values
#include <glm/glm.hpp>

//===================//
//  DECLARATION
//===================//

enum class PresetColor : char
{
	COLOR_BLACK,
	COLOR_WHITE,
	COLOR_RED,
	COLOR_GREEN,
	COLOR_BLUE,
	COLOR_ORANGE,
	COLOR_PURPLE
};

struct Color4D
{
	//This function is a constructor that uses float values, meant for 0.f-1.f range
	//'a' has default value of 1.f, means if value not provided then it will automatically be set to 1.f
	Color4D(float r, float g, float b, float a = 1.f);

	//This function is a constructor that uses unsigned char values, meant for 0-255 byte range
	//'a' has default value of 255, means if value not provided then it will automatically be set to 255
	Color4D(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255);

	//This function is a constructor that takes a Presetcolor as a parameter
	Color4D(PresetColor color);

	//Implicit const conversion for Color4D to glm::vec4
	//This is meant for passing Color4D to opengl directly
	operator glm::vec4() const;

	//Implicit conversion for Color4D to float[4]
	//This is meant for passing Color4D to imgui directly for InputVector4
	//Returns a pointer to the first element, use with caution.
	operator float* ();

	//data members
	float red;		//red
	float green;	//green
	float blue;		//blue
	float alpha;	//alpha (opacity)
};

#endif// __COLOR4D__