/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       player_component.hpp
\author     Ang Jing Ting (a.jingting@digipen.edu)
\brief      This file includes function declarations for the player component class.
\log        1/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PLAYER_COMPONENT__
#define __PLAYER_COMPONENT__

//===================//
//  HEADERS
//===================//
// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../Transform/transform_component.hpp"
#include "../Physics/physics_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class PlayerComponent : public Component
	{
	public:
		// default constructor
		PlayerComponent();

		std::string Serialize() override;
		void Deserialize(std::string const& data);

		bool isAlive; // indicates if the player is alive
		int health; // health of the player


	}; //end of class PlayerComponent
} //end of namespace Engine

#endif __PLAYER_COMPONENT__