/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		cpp_helper.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for loading native C++ scripts and 
			registering them with the scripting manager.
\log		14/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "cpp_helper.hpp"

// List of Native C++ Scripts
#include "player_behaviour.hpp"
#include "enemy_behaviour.hpp"
// -- add more if necessary

//===================//
//  DEFINITIONS
//===================//

void Engine::CppScriptLoader::Load(SystemServices& services, ScriptingManager& manager)
{
	manager.RegisterCppBehaviour<PlayerBehaviour>("Player [C++]", services);
	manager.RegisterCppBehaviour<EnemyBehaviour>("Enemy [C++]", services);
	// -- add more if necessary
}