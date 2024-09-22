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
#include "../Transform/transform_component.hpp"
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

			//pure virtual functions must be overidden in derived classes
			void Initialise() override;
			void Update() override;
			void Terminate() override;

			//update the entity's position every frame based on physics
			void UpdatePhysicsComponent(PhysicsComponent& physics, TransformComponent& transform);

	}; //end of class PhysicsSystem

	//applies a force to the object, resulting in an acceleration change
	void ApplyForce(PhysicsComponent& physics, Vector2D force);

	void ApplyFriction(PhysicsComponent& physics, float frictionCoefficient);

} //end of namespace Engine

#endif __PHYSICS_SYSTEM__