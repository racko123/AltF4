/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		renderer.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the Renderer. This will
			contain the various functions for rendering.
@log		18/09/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __RENDERER__ 
#define __RENDERER__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATION
//===================//
using VPSS = std::vector<std::pair<std::string, std::string>>;
namespace Graphics
{
	// Set the RGBA background color of window using floats
	void SetBackgroundColor(float, float, float, float);

	// Set the RGBA background color of window using int
	void SetBackgroundColor(int, int, int, int);

}




#endif /* __RENDERER__  */