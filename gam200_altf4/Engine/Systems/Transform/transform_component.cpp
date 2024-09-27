/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       transform_component.cpp
\author
\brief      This file contains the definitions of the transform component that holds the
			object's position, rotation, scale and parent if any.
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

		position_.Set(position.x, position.y);
		scale_.Set(scale.x, scale.y);
	}
}