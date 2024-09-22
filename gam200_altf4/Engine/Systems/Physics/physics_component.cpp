/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       physics_component.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the physics component class.
\log        21/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "physics_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// default constructor
	PhysicsComponent::PhysicsComponent() :
		isUsingExternalForces_(false),	//by default, cannot move
		velocity_(0.0f, 0.0f),
		acceleration_(0.0f, 0.0f),
		deltaTime_(0.1667f),
		mass_(1.0f) {}

	std::string PhysicsComponent::Serialize() 
	{ 
		return ""; 
	}

	void PhysicsComponent::Deserialize(std::string const& data) 
	{ 
		UNREFERENCED_PARAMETER(data); 
	}

}//end of namespace Engine