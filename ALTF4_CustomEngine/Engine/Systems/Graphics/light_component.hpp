/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       light_component.hpp
@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
@brief    	This file contains the declaration for the light component
@log		01/02/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __LIGHT_COMPONENT__ 
#define __LIGHT_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class LightComponent : public Engine::Component
	{
		public:
			//===================//
			// Interface
			//===================//
		
			// Default constructor that initialize light component
			LightComponent() {}

			// Currently only treated as a point light
			float brightness = 1.0f;
			float range = 1.0f;
			Color4D color = PresetColor::COLOR_WHITE;
	};
}


#endif// __LIGHT_COMPONENT__