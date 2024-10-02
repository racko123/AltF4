/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       player_system.hpp
\author     Ang Jing Ting (a.jingting@digipen.edu)
\brief      This file includes function declarations for the player system class.
\log        1/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PLAYER_SYSTEM__
#define __PLAYER_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../system.hpp"
#include "../Transform/transform_component.hpp"
#include "../Physics/physics_component.hpp"
#include "player_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class PlayerSystem : public System
	{
	public:
		using System::System;

		//pure virtual functions must be overidden in derived classes
		void Initialise() override;
		void Update() override;
		void Terminate() override;

		void PlayerMovementEvent();

	}; //end of class PlayerSystem

	void UpdatePlayerComponent(PlayerComponent& player, PhysicsComponent& physics, TransformComponent& transform);

	void UpdatePlayerPosition(PhysicsComponent& physics, TransformComponent& transform);

} //end of namespace Engine

#endif __PLAYER_SYSTEM__