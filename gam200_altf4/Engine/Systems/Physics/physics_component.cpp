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
	PhysicsComponent::PhysicsComponent() :
		useExternalForces_(false),	//by default, cannot move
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

	//mutator for ExternalForces
	void PhysicsComponent::SetUseExternalForces(bool use)
	{
		useExternalForces_ = use;
	}

	//accessor for ExternalForces
	bool PhysicsComponent::IsUsingExternalForces() const
	{
		return useExternalForces_;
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

	//mutator for delta time
	void PhysicsComponent::SetDeltaTime(float deltaTime)//mutator
	{
		deltaTime = deltaTime_;
	}

	//accessor for delta time
	float PhysicsComponent::GetDeltaTime() const //accessor
	{
		return deltaTime_;
	}

	//mutator for mass
	void PhysicsComponent::SetMass(float mass)
	{ 
		mass_ = mass; 
	}

	//accessor for mass
	float PhysicsComponent::GetMass() const
	{ 
		return mass_; 
	}
}//end of namespace Engine