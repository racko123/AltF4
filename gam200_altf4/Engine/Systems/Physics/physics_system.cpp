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
		: Engine::System("PhysicsSystem", cm) {}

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
		//updates all instances of TransformComponent and PhysicsComponent
		componentManager_.UpdateComponents<TransformComponent, PhysicsComponent>(UpdatePhysicsComponent);
	}

	//update the entity's position every frame based on physics
	void PhysicsSystem::UpdatePhysicsComponent(TransformComponent& transform, PhysicsComponent& physics)
	{
		physics.SetVelocity(physics.GetAcceleration() * physics.GetDeltaTime());	//velocity = acceleration * time
		Vector2D distanceTravelled = physics.GetVelocity() * physics.GetDeltaTime();//distance travelled = velocity * time
		Vector2D newPosition = distanceTravelled + transform.GetPosition();	//new position = distrance travelled + old position
		transform.SetPosition(newPosition);									//update the position
	}

	//applies a force to the object, resulting in an acceleration change
	void PhysicsSystem::ApplyForce(PhysicsComponent& physics, Vector2D force)
	{
		if (physics.IsUsingExternalForces()) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			//apply forces
			Vector2D accelerationChange = force / physics.GetMass(); //F=ma -> a=F/m
			physics.SetAcceleration(physics.GetAcceleration() + accelerationChange);
		}
		else
		{
			physics.SetVelocity(Vector2D{ 0,0 });	//set velocity to (0,0) -> dont move
		}
	}

	//if the rigid body can be influenced by externel forces, apply friction to it
	void PhysicsSystem::ApplyFriction(PhysicsComponent& physics, float frictionCoefficient)	//friction coefficient is typically between 0.f and 1.f
	{
		if (physics.IsUsingExternalForces()) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			Vector2D velocity = physics.GetVelocity();	//get current velocity of the rigid body
			float velocityMagnitude = ComputeLength(velocity);
			if (velocityMagnitude > 0)
			{
				Vector2D normalizedVelocity;
				NormalizeVector(-velocity, normalizedVelocity);	//gets the unit vector in the opposite direction (cus friction is opposite)
				Vector2D frictionUnitVector = normalizedVelocity * frictionCoefficient;
				Vector2D frictionForce = frictionUnitVector * physics.GetMass();	//friction force = friction unit vector * normal force(which is the mass)
				//apply the calculated friction
				Vector2D accelerationChange = frictionForce / physics.GetMass(); //F=ma -> a=F/m
				physics.SetAcceleration(physics.GetAcceleration() + accelerationChange);
			}
		}
	}
} //end of namespace Engine