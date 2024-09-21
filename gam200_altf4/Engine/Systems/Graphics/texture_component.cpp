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
#include "texture_component.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	void TextureComponent::Deserialize(std::string const& data)
	{
		std::istringstream iss{ data };
		iss >> modelRef_ >> shaderRef_;
		if (shaderRef_ == "texture")
		{
			isTexture_ = true;
		}
		else if (shaderRef_ == "color")
		{
			iss >> color_.x >> color_.y >> color_.z >> color_.w;
		}
	}
}