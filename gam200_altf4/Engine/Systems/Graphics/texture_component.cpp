/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       texture_component.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the texture component
@log		18/09/24 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "../../Precompiled/pch.hpp"
#include "texture_component.hpp"
#include <glm/gtc/matrix_transform.hpp>

//===================//
//  DEFINITION
//===================//

namespace Component
{
	void TextureComponent::init(const std::string& textureFileName, ShaderToUse shader)
	{
		modelRef_ = textureFileName;
		if (shader == ShaderToUse::TEXTURE)
		{
			shaderRef_ = "texture";
		}
		else if (shader == ShaderToUse::COLOR)
		{
			shaderRef_ = "color";
		}
		else
		{
			std::exit(EXIT_FAILURE);
		}
	}
}