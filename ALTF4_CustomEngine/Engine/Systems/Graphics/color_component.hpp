/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       color_component.hpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
@brief    	This file contains the definition for the color component. It draws either
			a line, square, circle or dot.
@log		22/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COLOR_COMPONENT__ 
#define __COLOR_COMPONENT__ 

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
	class ColorComponent : public Engine::Component
	{
	public:
		//===================//
		// Interface
		//===================//
		// Default constructor thaat initialize the model and shader ref to color
		ColorComponent() : modelRef_(), shaderRef_("color"), color_(PresetColor::COLOR_BLACK), layer(0) {}

		// Get the reference to the shader program
		const std::string& GetShaderRef() const { return shaderRef_; };

		// get the reference to the model or mesh
		const std::string& GetModelRef() const { return modelRef_; };

		// Get the color of the component
		const Color4D GetColor() const { return color_; };

		// Set the color of the component
		void SetColor(float r, float g, float b, float a) { color_ = Color4D(r, g, b, a); };
	
		//===================//
		// Data Member
		//===================//
		std::string modelRef_;
		std::string shaderRef_;	
		Color4D color_;

		int layer;
	};
}


#endif// __COLOR_COMPONENT__