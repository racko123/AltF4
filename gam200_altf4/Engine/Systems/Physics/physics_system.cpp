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

	void PhysicsSystem::Update() {
		//retrieve object pool for transform
		ObjectPool<TransformComponent>& transformPool = componentManager_.GetComponentPool<TransformComponent>();
		//retrieve object pool for physics
		ObjectPool<PhysicsComponent>& physicsPool = componentManager_.GetComponentPool<PhysicsComponent>();

		//iterate through all active objects in the physics pool
		for (size_t index : physicsPool.GetAllActiveObjectIndexes())
		{
			if (transformPool.IsObjectActive(index))	//if the corresponding transform pool is also active,
			{	
				TransformComponent& transformComponent = transformPool.GetObjectReference(index);	//retrieve reference to transformComponent
				PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index);			//retrieve reference to physicsComponent

				//update physics based on the current state
				UpdatePhysicsComponent(physicsComponent, transformComponent);
			}
		}
	}

	void PhysicsSystem::Terminate() {}

	//update the entity's position every frame based on physics
	void PhysicsSystem::UpdatePhysicsComponent(PhysicsComponent& physics, TransformComponent& transform)
	{
		physics.velocity_ = (physics.acceleration_ * physics.deltaTime_);	//velocity = acceleration * time
		Vector2D distanceTravelled = physics.velocity_ * physics.deltaTime_;//distance travelled = velocity * time
		Vector2D newPosition = distanceTravelled + transform.position_;	//new position = distrance travelled + old position
		transform.position_ = newPosition;									//update the position
		physics.velocity_ = Vector2D{ 0,0 };	//set back to 0 cus no longer moving
	}

	//applies an instaneous force to the object, resulting in an acceleration change
	void ApplyForce(PhysicsComponent& physics, Vector2D force)
	{
		if (physics.isUsingExternalForces_) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			//apply forces
			Vector2D accelerationChange = force / physics.mass_; //F=ma -> a=F/m
			physics.acceleration_ = physics.acceleration_ + accelerationChange;
			physics.acceleration_ = Vector2D(0, 0);	//set back to 0 because it's just an instantaneous force, value must go back to (0,0)
		}
		else
		{
			physics.acceleration_ = Vector2D(0, 0);	//no acceleration
		}
	}

	//if the rigid body can be influenced by externel forces, apply friction to it
	void ApplyFriction(PhysicsComponent& physics, float frictionCoefficient)	//friction coefficient is typically between 0.f and 1.f
	{
		if (physics.isUsingExternalForces_) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			Vector2D velocity = physics.velocity_;	//get current velocity of the rigid body
			float velocityMagnitude = ComputeLength(velocity);
			if (velocityMagnitude > 0)
			{
				Vector2D normalizedVelocity;
				NormalizeVector(-velocity, normalizedVelocity);	//gets the unit vector in the opposite direction (cus friction is opposite)
				Vector2D frictionUnitVector = normalizedVelocity * frictionCoefficient;
				Vector2D frictionForce = frictionUnitVector * physics.mass_;	//friction force = friction unit vector * normal force(which is the mass)
				//apply the calculated friction
				Vector2D accelerationChange = frictionForce / physics.mass_; //F=ma -> a=F/m
				physics.acceleration_ = physics.acceleration_ + accelerationChange;
			}
		}
	}
} //end of namespace Engine