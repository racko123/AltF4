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
	// parameterised constructor for the PhysicsComponent class that includes the velocity,
	// acceleration, mass, and transform.
	PhysicsComponent::PhysicsComponent(TransformComponent& transform)
		: transform_(transform), velocity_(), acceleration_(), mass_(1.0f) {}

	std::string PhysicsComponent::Serialize() 
	{ 
		return ""; 
	}

	void PhysicsComponent::Deserialize(std::string const& data) 
	{ 
		UNREFERENCED_PARAMETER(data); 
	}

	//applies a force to the object, resulting in an acceleration change
	void PhysicsComponent::ApplyForce(Vector2D force)
	{
		Vector2D accelerationChange = force / mass_; //F=ma -> a=F/m
		acceleration_ += accelerationChange;
	}

	//mutator for velocity
	void PhysicsComponent::SetVelocity(Vector2D velocity) 
	{ 
		velocity_ = velocity; 
	}

	//accessor for velocity
	Vector2D PhysicsComponent::GetVelocity() const
	{ 
		return velocity_; 
	}				

	//mutator for acceleration
	void PhysicsComponent::SetAcceleration(Vector2D acceleration)
	{ 
		acceleration_ = acceleration; 
	}	

	//accessor for acceleration
	Vector2D PhysicsComponent::GetAcceleration() const
	{ 
		return acceleration_; 
	}						

	//mutator for mass
	void PhysicsComponent::SetMass(float mass) //mutator
	{ 
		mass_ = mass; 
	}	

	//accessor for mass
	float PhysicsComponent::GetMass() const //accessor
	{ 
		return mass_; 
	}		
}