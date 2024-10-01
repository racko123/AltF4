/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       player_component.cpp
\author     Ang Jing Ting (a.jingting@digipen.edu)
\brief      This file includes function definitions for the player component class.
\log        1/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "player_component.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	// default constructor
	PlayerComponent::PlayerComponent() : isAlive(true), health(5) {}

}//end of namespace Engine