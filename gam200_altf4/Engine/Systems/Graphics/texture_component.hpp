/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       texture_component.hpp
\author     Lim Jun Kiat (junkiat.lim@digipen.edu)
\brief      This file contains declarations for the texture component.
\log        18/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __TEXTURE_COMPONENT__ 
#define __TEXTURE_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the common interface for all components
#include "../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Component
{
	class TextureComponent : public Engine::Component
	{
		std::string modelRef_;
		GLuint shaderRef_;
	};
}






#endif