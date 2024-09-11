/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		system_manager.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for the SystemManager class, which is 
			responsible for managing the lifecycle of systems within the engine.
\log		11/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "system_manager.hpp"

//===================//
//  DEFINITION
//===================//

void Engine::SystemManager::initialiseSystems()
{
	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		system.second.get()->initialise();
	}
}

void Engine::SystemManager::updateSystems()
{
	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		system.second.get()->update();
	}
}

void Engine::SystemManager::terminateSystems()
{
	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		system.second.get()->terminate();
	}
}

void Engine::SystemManager::clear()
{
	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		system.second.reset();
	}

	systems_.clear();
}