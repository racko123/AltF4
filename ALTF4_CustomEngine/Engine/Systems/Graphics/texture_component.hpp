/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       texture_component.hpp
@author  	Lim Jun Kiat (junkiat.lim@digipen.edu)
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

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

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
		
		// Default constructor that initialize the shader ref to texture
		TextureComponent() : modelRef_(), shaderRef_("texture")/*, layer(0)*/ {}

		// Get the reference to the shader program
		std::string GetShaderRef() const { return shaderRef_; };

		// Get the reference to the model or mesh
		std::string GetModelRef() const { return modelRef_; };

		// Set the model model
		void SetModel(std::string model) { modelRef_ = model; };
		
	//private:
		//===================//
		// Data Member
		//===================//
		std::string modelRef_;
		std::string shaderRef_;
		bool enablePostProcessing = false;
		bool enableLighting = false;
	};
}


#endif// __TEXTURE_COMPONENT__