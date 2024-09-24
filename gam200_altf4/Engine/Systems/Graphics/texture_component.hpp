/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       texture_component.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the texture component
@log		18/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __TEXTURE_COMPONENT__ 
#define __TEXTURE_COMPONENT__ 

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
	class TextureComponent : public Engine::Component
	{
	public:
		//===================//
		// Interface
		//===================//
		
		// Default constructor thaat initialize the shader ref to texture
		TextureComponent() : modelRef_(), shaderRef_("texture") {}

		// Serialize the data
		std::string Serialize() override { return ""; }

		// Deserialize the data 
		void Deserialize(std::string const& data) override;

		// Get the reference to the shader program
		std::string GetShaderRef() const { return shaderRef_; };

		// Get the reference to the model or mesh
		std::string GetModelRef() const { return modelRef_; };

	private:
		//===================//
		// Data Member
		//===================//
		std::string modelRef_;
		std::string shaderRef_;
	};
}


#endif	// __TEXTURE_COMPONENT__