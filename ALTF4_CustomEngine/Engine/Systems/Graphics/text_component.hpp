/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       color_component.hpp
@author  	a.jingting@digipen.edu
@brief    	This file contains the definition for the text component.
@log		31/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __TEXT_COMPONENT__ 
#define __TEXT_COMPONENT__ 

//===================//
//  HEADERS
//===================//

// Provides the common interface for all components
#include "../../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class TextComponent : public Engine::Component
	{
	public:
		//===================//
		// Interface
		//===================//
		// Default constructor thaat initialize the model and shader ref to color
		TextComponent() : modelRef_(), shaderRef_("text"), fontName_() {}

		// Get the reference to the shader program
		const std::string& GetShaderRef() const { return shaderRef_; };

		// get the reference to the model or mesh
		const std::string& GetModelRef() const { return modelRef_; };

		std::string layer;
		//===================//
		// Data Member
		//===================//
		std::string modelRef_;
		std::string shaderRef_;
		std::string fontName_;
		std::string textContent_;
	};
}


#endif// __TEXT_COMPONENT__