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
			// Registers a new system via its type index.
			template<typename T>
			void registerSystem();

			// Initialises all registered systems.
			void initialiseSystems();

			// Updates all registered systems.
			void updateSystems();

			// Terminates all registered systems.
			void terminateSystems();

			// Sends a message to the system via its type index.
			template<typename T>
			void sendMessage(std::string const& message);

			// Clears all registered system.
			void clear();

		private:
			// Stores registered systems mapped by their type index.
			std::vector<std::pair<std::type_index, std::unique_ptr<System>>> systems_;
	};
}

//===================//
//  DEFINITIONS
//===================//

template<typename T>
void Engine::SystemManager::registerSystem()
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

	systems_.emplace_back(typeIndex, std::make_unique<T>());
}

template<typename T>
void Engine::SystemManager::sendMessage(std::string const& message)
{
	static_assert(std::is_base_of<System, T>::value, "T must be derived from System");

	std::type_index typeIndex = std::type_index(typeid(T));

	for (std::pair<std::type_index, std::unique_ptr<System>>& system : systems_)
	{
		if (system.first == typeIndex)
		{
			system.second.get()->receiveMessage(message);
		}
	}
}
#endif __SYSTEM_MANAGER__