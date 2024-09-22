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
	float PhysicsSystem::deltaTime = 0.1667f;//60fps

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
		//physics.velocity_ += (physics.acceleration_ * PhysicsSystem::deltaTime);	//velocity = acceleration * time
		ApplyFriction(physics); //apply friction to slow down the object over time
		Vector2D distanceTravelled = physics.velocity_ * PhysicsSystem::deltaTime;//distance travelled = velocity * time
		Vector2D newPosition = distanceTravelled + transform.position_;	//new position = distrance travelled + old position
		transform.position_ = newPosition;									//update the position
	}

	//calculate force
	Vector2D CalculateForce(Vector2D direction, float forceValue)
	{
		return direction * forceValue;
	}

	//applies an instaneous force to the object, resulting in an acceleration change
	void ApplyForce(PhysicsComponent& physics, Vector2D force)
	{
		if (physics.isUsingExternalForces_) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			//apply forces
			physics.velocity_ += force / physics.mass_;//F=ma -> a=F/m
		}
	}

	//if the rigid body can be influenced by externel forces, apply friction to it
	void ApplyFriction(PhysicsComponent& physics)
	{
		if (physics.isUsingExternalForces_) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		{
			if (physics.velocity_.IsZero() == false)
			{
				//slow object based on friction and delta time
				physics.velocity_ *= std::pow(physics.frictionFactor_, PhysicsSystem::deltaTime);

				//stop the object if velocity is very small
				if (ComputeLength(physics.velocity_) < 0.01f)
				{
					physics.velocity_ = Vector2D{ 0, 0 };
				}
			}
			//Vector2D velocity = physics.velocity_;	//get current velocity of the rigid body
			//float velocityMagnitude = ComputeLength(velocity);
			//if (velocityMagnitude > 0)
			//{
			//	Vector2D normalizedVelocity;
			//	NormalizeVector(physics.velocity_, normalizedVelocity);
			//	//calculate the friction force magnitude: F_friction = mu * mass * gravity
			//	float frictionForceMagnitude = physics.frictionCoefficient_ * physics.mass_ * 9.81f; //assuming Earth gravity
			//	//calculate the change in velocity due to friction (force / mass gives acceleration)
			//	Vector2D frictionForce = normalizedVelocity * -frictionForceMagnitude;
			//	Vector2D velocityChange = frictionForce * deltaTime_ / physics.mass_; // F = ma, so dv = (F/m) * dt
			//
			//	// If friction would stop the object (i.e., the friction is greater than the current velocity)
			//	if (ComputeLength(velocityChange) >= velocityMagnitude)
			//	{
			//		physics.velocity_ = Vector2D{ 0, 0 }; // Stop the object
			//	}
			//	else
			//	{
			//		// Otherwise, reduce the velocity by the friction amount
			//		physics.velocity_ += velocityChange;
			//	}
			//}
		}
	}
} //end of namespace Engine