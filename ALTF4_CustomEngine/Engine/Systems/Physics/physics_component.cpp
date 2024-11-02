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
//  DEFINITION
//===================//

namespace Engine
{
	//default constructor
	PhysicsComponent::PhysicsComponent() :
		isUsingExternalForces(false),	//by default, cannot move
		velocity(0.0f, 0.0f),
		mass(1.0f)
		//frictionFactor(0.99f)
		{}

}//end of namespace Engine