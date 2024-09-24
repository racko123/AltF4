/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		collision_system.hpp
\author		Hermione See (h.see@digipen.edu)
\brief		This file contains declarations for Collision System class that handles all
			the processes of collision component data.
\log		20/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COLLISION_SYSTEM_H__ 
#define __COLLISION_SYSTEM_H__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "../Transform/transform_component.hpp"
#include "../Physics/physics_component.hpp"
#include "collision.hpp"
#include "collision_component.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class CollisionSystem : public System
	{
	public:
		// Forward construction from system.
		using System::System;

		// Initialises the collision system.
		void Initialise() override;

		// Updates the collision system.
		void Update() override;

		// Terminates the collision system.
		void Terminate() override;

		// iterates through all active collision objects and checks collisions between all
		void CheckCollisions();

		// called when a collision is detected
		void DetectedCollision(size_t objectA, size_t objectB, float timeOfCollision);

	};

}

#endif __COLLISION_SYSTEM_H__