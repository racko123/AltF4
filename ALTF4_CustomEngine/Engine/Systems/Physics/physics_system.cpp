/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       physics_system.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the implementation of the PhysicsSystem class, responsible
			for handling the physics calculations and interactions between physics components
			and transform components. The system includes functions for applying forces,
			updating entity positions, and applying friction.
\log        21/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "physics_system.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	//initializes the physics system by registering the PhysicsComponent,
	//this allows the system to interact with physics components
	void PhysicsSystem::Initialise()
	{
		//register physics component, every component must first be registered
		//allows the physics system to interact with physics component
		COMPONENT_MANAGER.RegisterComponent<PhysicsComponent>("PhysicsComponent");
	}

	//updates the physics system for all active objects.
	void PhysicsSystem::Update()
	{
		if (SCRIPT_MANAGER.isInGameStatePaused) return;

		ObjectPool<TransformComponent>& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();	//retrieve object pool for transform
		ObjectPool<PhysicsComponent>& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();			//retrieve object pool for physics
		ObjectPool<ForcesComponent>& forcesPool = COMPONENT_MANAGER.GetComponentPool<ForcesComponent>();			//retrieve object pool for forces
		
		//this loop specifies the number of fixed physics updates to perform in one call to Update()
		//ensures that the physics calculations inside it are executed exactly fixedTimeSteps times
		for (int step = 0; step < Window::GLFWApplication::fixedTimeSteps; ++step)
		{
			//iterate through all active objects in the physics pool
			for (size_t index : physicsPool.GetAllActiveObjectIndexes())
			{
				if (transformPool.IsObjectActive(index) ||
					physicsPool.IsObjectActive(index))	//if the corresponding transform pool is also active,
				{	
					if (forcesPool.IsObjectActive(index))
					{
						ForcesComponent& forcesComponent = forcesPool.GetObjectReference(index); 			//retrieve reference to forcesComponent
						TransformComponent& transformComponent = transformPool.GetObjectReference(index); 	//retrieve reference to transformComponent
						PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index); 		//retrieve reference to physicsComponent

						// use forces
						//update physics based on the current state
						UpdatePhysicsComponent(forcesComponent, physicsComponent, transformComponent);
					}
					else
					{
						TransformComponent& transformComponent = transformPool.GetObjectReference(index); 	//retrieve reference to transformComponent
						PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index); 		//retrieve reference to physicsComponent
						
						// old implementation
						//update physics based on the current state
						UpdatePhysicsComponent(physicsComponent, transformComponent);
					}
				}
			}
		}
	}

	void PhysicsSystem::DrawDebug()
	{
		//retrieve object pool for transform
		ObjectPool<TransformComponent>& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
		//retrieve object pool for physics
		ObjectPool<PhysicsComponent>& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

		Matrix3x3 cameraTransform;
		if (SCENE_MANAGER.GetCurrentGameState() == GameState::Playing)
		{
			cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();
		}
		else
		{
			cameraTransform = CAMERA_MANAGER.GetEditorCameraMatrix();
		}
		
		//iterate through all active objects in the physics pool
		for (size_t index : physicsPool.GetAllActiveObjectIndexes())
		{
			if (transformPool.IsObjectActive(index))
			{
				TransformComponent& transformComponent = transformPool.GetObjectReference(index);	//retrieve reference to transformComponent
				PhysicsComponent& physicsComponent = physicsPool.GetObjectReference(index);			//retrieve reference to physicsComponent
				
				if (physicsComponent.velocity.IsZero()) continue;

				GRAPHICS_MANAGER.DebugDrawLine(ASSET_MANAGER.GetShader("color"), transformComponent.position,
					transformComponent.position + physicsComponent.velocity, cameraTransform);

				GRAPHICS_MANAGER.DebugDrawCircle(ASSET_MANAGER.GetShader("color"), transformComponent.position + physicsComponent.velocity, 
					15, cameraTransform);
			}
		}
	}

	//cleans up or finalizes any resources when the physics system is no longer needed
	void PhysicsSystem::Terminate() {}

	//update the entity's position based on the velocity and time
	void PhysicsSystem::UpdatePhysicsComponent(ForcesComponent& forces, PhysicsComponent& physics, TransformComponent& transform)
	{
		physics.velocity = forces.summedForces;	//updates the velocity according to the calculated summed forces
		//ApplyFriction(physics); //apply friction to slow down the object over time
		Vector2D distanceTravelled = physics.velocity * FIXED_DELTA_TIME;		//distance travelled = velocity * time
		Vector2D newPosition = distanceTravelled + transform.position;			//new position = distrance travelled + old position
		transform.position = newPosition;										//update the position
	}

	void PhysicsSystem::UpdatePhysicsComponent(PhysicsComponent& physics, TransformComponent& transform)
	{
		//if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
		if (physics.isUsingExternalForces) 
		{
			if (physics.velocity.IsZero() == false)
			{
				//slow object based on friction and delta time
				physics.velocity *= std::pow(physics.frictionFactor, FIXED_DELTA_TIME);

				//stop the object if velocity is very small
				if (ComputeLength(physics.velocity) < 10.0f) { physics.velocity = Vector2D{ 0, 0 }; }
			}
		}

		Vector2D distanceTravelled = physics.velocity * FIXED_DELTA_TIME;		//distance travelled = velocity * time
		Vector2D newPosition = distanceTravelled + transform.position;			//new position = distrance travelled + old position
		transform.position = newPosition;										//update the position
	}

	//calculate the force for a direction and amount
	//Vector2D CalculateForce(Vector2D direction, float forceValue)
	//{
	//	return direction * forceValue;
	//}

	//applies an instaneous force to the object, resulting in an acceleration change
	//void ApplyForce(PhysicsComponent& physics, Vector2D force)
	//{
	//	if (physics.isUsingExternalForces) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
	//	{
	//		//apply forces
	//		physics.velocity += force / physics.mass;	//F=ma -> a=F/m, add the calculated accelerated to the velocity
	//	}
	//}

	//if the rigid body can be influenced by externel forces, apply friction to it
	//void ApplyFriction(PhysicsComponent& physics)
	//{
	//	if (physics.isUsingExternalForces) //if the rigid body should be influenced by external forces (e.g friction/applied forces from other things)
	//	{
	//		if (physics.velocity.IsZero() == false)
	//		{
	//			//slow object based on friction and delta time
	//			physics.velocity *= std::pow(physics.frictionFactor, FIXED_DELTA_TIME);
	//
	//			//stop the object if velocity is very small
	//			if (ComputeLength(physics.velocity) < 10.0f) { physics.velocity = Vector2D{ 0, 0 }; }
	//		}
	//	}
	//}

} //end of namespace Engine