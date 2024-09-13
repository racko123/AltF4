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

// void Engine::SystemManager::InitialiseSystems()
// {
// 	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
// 	{
// 		system.second.get()->Initialise();
// 	}
// }

// void Engine::SystemManager::UpdateSystems()
// {
// 	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
// 	{
// 		system.second.get()->Update();
// 	}
// }

// void Engine::SystemManager::TerminateSystems()
// {
// 	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
// 	{
// 		system.second.get()->Terminate();
// 	}
// }

void Engine::SystemManager::SendSystemMessageToAll(SystemMessageIdentifier messageId)
{
	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		system.second.get()->ReceiveSystemMessage(messageId);
	}
}

void Engine::SystemManager::SendSystemMessage(std::string const& systemName, std::string const& message)
{
	auto it = systemNameToTypeMap_.find(systemName);

	if (it == systemNameToTypeMap_.end())
	{
		THROW_ERROR(systemName + " is not registered in SystemManager.");
	}

	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		if (system.first == it->second)
		{
			system.second.get()->ReceiveSystemMessage(message);
		}
	}
}

void Engine::SystemManager::SendSystemMessage(std::string const& systemName, SystemMessageIdentifier messageId)
{
	auto it = systemNameToTypeMap_.find(systemName);

	if (it == systemNameToTypeMap_.end())
	{
		THROW_ERROR(systemName + " is not registered in SystemManager.");
	}

	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		if (system.first == it->second)
		{
			system.second.get()->ReceiveSystemMessage(messageId);
		}
	}
}

void Engine::SystemManager::Clear()
{
	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		system.second.reset();
	}

	systemNameToTypeMap_.clear();
	systems_.clear();
}