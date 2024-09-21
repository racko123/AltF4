/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       physics_system.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the physics system class.
\log        21/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "physics_system.hpp"

namespace Engine
{
	PhysicsSystem::PhysicsSystem(Engine::ComponentManager& cm)
		: Engine::System("PhysicsSystem", cm), deltaTime_(0.f) {}

	//sets up the physics system when it is first being created
	void PhysicsSystem::Initialise()
	{
		//register physics component, every component must first be registered
		//allows the physics system to interact with physics component
		componentManager_.RegisterComponent<PhysicsComponent>("PhysicsComponent");
	}

	//performs updates to all components relating to physics
	void PhysicsSystem::Update()
	{
		//SetDeltaTime(GetDt());
		deltaTime_ = 0.1667f;	//temporary value
		//updates all instances of TransformComponent and PhysicsComponent
		componentManager_.UpdateComponents<TransformComponent, PhysicsComponent>(UpdatePhysicsComponent);
	}

	//update the entity's position every frame based on physics
	void PhysicsSystem::UpdatePhysicsComponent(TransformComponent& transform, PhysicsComponent& physics)
	{
		physics.SetVelocity(physics.GetAcceleration() * GetDeltaTime());	//velocity = acceleration * time
		Vector2D distanceTravelled = physics.GetVelocity() * GetDeltaTime();//distance travelled = velocity * time
		Vector2D newPosition = distanceTravelled + transform.GetPosition();	//new position = distrance travelled + old position
		transform.SetPosition(newPosition);									//update the position
	}

	void PhysicsSystem::SetDeltaTime(float deltaTime)//mutator
	{
		deltaTime = deltaTime_;
	}	

	float PhysicsSystem::GetDeltaTime() const //accessor
	{ 
		return deltaTime_; 
	}				
} //end of namespace Engine