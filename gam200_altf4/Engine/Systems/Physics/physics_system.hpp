/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       physics_system.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the physics system class.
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
#include "../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "physics_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class PhysicsSystem : public Engine::System
	{
		public:
			PhysicsSystem(Engine::ComponentManager& cm);

			//sets up the physics system when it is first being created
			void Initialise() override;

			//performs updates to all components relating to physics
			void Update() override;

			//update the entity's position every frame based on physics
			void UpdatePhysicsComponent(TransformComponent& transform, PhysicsComponent& physics);

			//applies a force to the object, resulting in an acceleration change
			void ApplyForce(PhysicsComponent& physics, Vector2D force);

			void ApplyFriction(PhysicsComponent& physics, float frictionCoefficient);
	}; //end of class PhysicsSystem
} //end of namespace Engine

#endif __PHYSICS_SYSTEM__