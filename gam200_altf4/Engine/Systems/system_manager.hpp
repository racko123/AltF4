/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		system_manager.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the SystemManager class, which is 
			responsible for managing the lifecycle of systems within the engine.
\log		11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __SYSTEM_MANAGER__ 
#define __SYSTEM_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Provides the system base class
#include "system.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	// The class manages the lifecycle of systems within the engine.
	class SystemManager
	{
		public:
			// Parameterised constructor for system manager to hold a reference to
			// the component manager.
			SystemManager(ComponentManager& componentManager);

			// Registers a new system via its type index.
			template<typename T>
			void RegisterSystem();

			// Sends an indexed meesage to all systems.
			void SendSystemMessageToAll(SystemMessageIdentifier messageId);

			// Sends a message to the system via its type index using a template typename T.
			template<typename T>
			void SendSystemMessage(std::string const& message);

			// Sends an indexed message to the system via its type index using a template typename T.
			template<typename T>
			void SendSystemMessage(SystemMessageIdentifier messageId);

			// Sends a message to the system via its name.
			void SendSystemMessage(std::string const& systemName, std::string const& message);

			// Sends an indexed message to the system via its name.
			void SendSystemMessage(std::string const& systemName, SystemMessageIdentifier messageId);

			// Clears all registered system.
			void Clear();

		private:
			// Reference to the component manager.
			ComponentManager& componentManager_;

			// Stores registered systems mapped by their type index.
			std::vector<std::pair<std::type_index, std::unique_ptr<System>>> systems_;
			
			// Stores a string literal map to a std::type_index
			std::unordered_map<std::string, std::type_index> systemNameToTypeMap_;
	};
}

//===================//
//  DEFINITIONS
//===================//

template<typename T>
void Engine::SystemManager::RegisterSystem()
{
	static_assert(std::is_base_of<System, T>::value, "T must be derived from System");

	std::type_index typeIndex = std::type_index(typeid(T));

	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		if (system.first == typeIndex)
		{
			THROW_ERROR("Referenced system is already registered.");
		}
	}
	
	systems_.emplace_back(typeIndex, std::make_unique<T>(componentManager_));
	systemNameToTypeMap_.emplace(systems_.back().second.get()->GetName(), typeIndex);
}

template<typename T>
void Engine::SystemManager::SendSystemMessage(std::string const& message)
{
	static_assert(std::is_base_of<System, T>::value, "T must be derived from System");

	std::type_index typeIndex = std::type_index(typeid(T));

	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		if (system.first == typeIndex)
		{
			system.second.get()->ReceiveSystemMessage(message);
		}
	}
}

template<typename T>
void Engine::SystemManager::SendSystemMessage(SystemMessageIdentifier messageId)
{
	static_assert(std::is_base_of<System, T>::value, "T must be derived from System");

	std::type_index typeIndex = std::type_index(typeid(T));

	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		if (system.first == typeIndex)
		{
			system.second.get()->ReceiveSystemMessage(messageId);
		}
	}
}

#endif __SYSTEM_MANAGER__