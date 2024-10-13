/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		logic_system.hpp
@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
@brief    	This file contains the declaration for the Logic System. This system will
			handle the registeration, starting and update for behaviours of objects.
@log		12/10/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __LOGIC_SYSTEM__ 
#define __LOGIC_SYSTEM__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

// Provides the system interface
#include "../system.hpp"

// Lua Behaviours for registeration
#include "lua_behaviour.hpp"

// Provides the logic component class
#include "logic_component.hpp"

// Object Behaviours for registeration
#include "player_behaviour.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class LogicSystem : public System
	{
		// Forawrd System constructor
		using System::System;

		public:
			// Register behaviour into the logic system
			template<typename T>
			void RegisterBehaviour(std::string const& behaviourName);

			void RegisterScript(std::string const& behaviourName, std::string const& path);
			void LoadScripts();
			void UnloadScripts();

			// Initialise the logic system. This will register the components and behaviours
			void Initialise() override;

			// Update the logic system. This will update all logic components with behaviours
			void Update() override;

			// Terminate the logic system.
			void Terminate() override;

		private:
			sol::state luaInterpretor_;
			std::unordered_map<std::string, std::unique_ptr<Behaviour>> behaviours_;
	};
}

//===================//
//  DEFINTIONS
//===================//

template<typename T>
void Engine::LogicSystem::RegisterBehaviour(std::string const& behaviourName)
{
	static_assert(std::is_base_of<Behaviour, T>::value, "T must be derived from Behaviour");

	if (behaviours_.find(behaviourName) != behaviours_.end())
	{
		THROW_ERROR("Referenced behaviour " + behaviourName + " is already registered.");
	}

	behaviours_[behaviourName] = std::make_unique<T>(services_);
}

#endif // end of __LOGIC_SYSTEM__