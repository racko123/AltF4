/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       physics_system.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the PhysicsSystem class, responsible
			for managing the physics components of entities, including applying forces,
			updating positions, and handling physics-based interactions.
\log        21/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PHYSICS_SYSTEM__
#define __PHYSICS_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "../Transform/transform_component.hpp"
#include "physics_component.hpp"
#include "forces_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class PhysicsSystem : public System
	{
		public:
			using System::System;

			//pure virtual functions must be overidden in derived classes

			//initialises the physics system by registering the PhysicsComponent, allows the system to interact with physics components
			void Initialise() override;

			//updates the physics system for all active objects
			void Update() override;

			// draw debug objects
			void DrawDebug() override;

			//cleans up or finalizes any resources when the physics system is no longer needed
			void Terminate() override;

			//update the entity's position every frame based on physics
			void UpdatePhysicsComponent(ForcesComponent& forces, PhysicsComponent& physics, TransformComponent& transform);

			// old implementation
			//update the entity's position every frame based on physics
			void UpdatePhysicsComponent(PhysicsComponent& physics, TransformComponent& transform);

	}; //end of class PhysicsSystem

	////calculate the force for a direction and amount
	//Vector2D CalculateForce(Vector2D direction, float forceValue);

	////applies a force to the object, resulting in an acceleration change
	//void ApplyForce(PhysicsComponent& physics, Vector2D force);

	////applies a friction force to the object, slowing it down
	//void ApplyFriction(PhysicsComponent& physics);

} //end of namespace Engine

#endif// __PHYSICS_SYSTEM__