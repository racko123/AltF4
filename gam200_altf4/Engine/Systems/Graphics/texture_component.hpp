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

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the common interface for all components
#include "../../Components/component.hpp"

//===================//
//  DECLARATIONS
//===================//
enum ShaderToUse
{
	TEXTURE = 0,
	COLOR
};

namespace Component
{
	class TextureComponent : public Engine::Component
	{
	public:
		//===================//
		// Interface
		//===================//
		TextureComponent() : modelRef_(), shaderRef_() {}
		void init(const std::string& textureFileName, ShaderToUse shader = ShaderToUse::TEXTURE);

		std::string Serialize() override { return ""; }
		void Deserialize(std::string const& data) override { UNREFERENCED_PARAMETER(data); }
	//private:
		//===================//
		// Data Member
		//===================//
		std::string modelRef_;
		std::string shaderRef_;
	};
}






#endif