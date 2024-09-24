/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       color_component.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the color component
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
		ColorComponent() : modelRef_(), shaderRef_("color") {}

		// Serialize the data
		std::string Serialize() override { return ""; }

		// Deserialize the data
		void Deserialize(std::string const& data) override;

		// Get the reference to the shader program
		const std::string& GetShaderRef() const { return shaderRef_; };

		// get the reference to the model or mesh
		const std::string& GetModelRef() const { return modelRef_; };

		// Get the color of the component
		const glm::vec4& GetColor() const { return color_; };

		// Set the color of the component
		void SetColor(float r, float g, float b, float a);


	private:
		//===================//
		// Data Member
		//===================//
		std::string modelRef_;
		std::string shaderRef_;
		glm::vec4 color_{};
	};
}


#endif	// __COLOR_COMPONENT__