/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		renderer.cpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the Renderer. This will
			contain the various functions for rendering.
@log		18/09/2024 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "renderer.hpp"


//===================//
//  DEFINITION
//===================//
namespace Graphics
{
	void SetBackgroundColor(float r, float g, float b, float a)
	{
		glClearColor(r, g, b, a);
	}


	void SetBackgroundColor(int r, int g, int b, int a)
	{
		glClearColor(r / 255.f, g / 255.f, b / 255.f, a / 255.f);
	}



}