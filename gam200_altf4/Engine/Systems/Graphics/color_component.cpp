/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       texture_component.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the definition for the texture component
@log		22/09/24 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "color_component.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	void ColorComponent::Deserialize(std::string const& data)
	{
		std::istringstream iss{ data };
		iss >> modelRef_ >> color_.x >> color_.y >> color_.z >> color_.w;
	}


	void ColorComponent::SetColor(float r, float g, float b, float a)
	{
		color_ = glm::vec4{ r, g, b, a };
	}
}