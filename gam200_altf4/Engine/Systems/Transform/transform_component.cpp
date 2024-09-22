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
#include "transform_component.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	void TransformComponent::Deserialize(std::string const& data)
	{
		std::istringstream iss{ data };
		glm::vec2 position{};
		glm::vec2 scale{};
		
		iss >> position.x >> position.y;
		iss >> scale.x >> scale.y;
		iss >> rotation_;

		position_.SetX(position.x);
		position_.SetY(position.y);
		scale_.SetX(scale.x);
		scale_.SetY(scale.y);
	}
}