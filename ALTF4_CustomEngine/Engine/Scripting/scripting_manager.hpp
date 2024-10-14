/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		scripting_manager.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the ScriptManager class, which is
			responsible for managing lua scripts within the engine.
\log		11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __SCRIPTING_MANAGER__ 
#define __SCRIPTING_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Provides the Behaviour base class
#include "behaviour.hpp"

// Provides the Lua Behaviour class
#include "lua_behaviour.hpp"

// Provides native C++ scripts
#include "InternalScripts/internal_script_loader.hpp"

#include "../Objects/game_object_manager.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	enum class BehaviourFunctionType : char
	{
		Start,
		Update,
		Exit
	};

	class ScriptingManager
	{
		public:
			void Initialise();
			void SetupLuaBindings(GameObjectManager& gameObjectManager);

			// Register behaviour
			template<typename T>
			void RegisterBehaviour(std::string const& behaviourName);

			// Register lua behaviour
			void RegisterLuaBehaviour(std::string const& behaviourName, std::string const& path);
			
			bool LoadLuaScripts();

			bool IsBehaviourRegistered(std::string const& behaviourName);
			void CallBehaviour(size_t identifier, std::string const& behaviourName, BehaviourFunctionType type);

		private:
			std::string const scriptFilePath{ "Assets/Scripts/" };
			sol::state luaInterpretor_;
			std::unordered_map<std::string, std::unique_ptr<Behaviour>> behaviours_;
	};
}

//===================//
//  DEFINITIONS
//===================//

template<typename T>
void Engine::ScriptingManager::RegisterBehaviour(std::string const& behaviourName)
{
	static_assert(std::is_base_of<Behaviour, T>::value, "T must be derived from Behaviour");

	if (behaviours_.find(behaviourName) != behaviours_.end())
	{
		THROW_ERROR("Referenced behaviour " + behaviourName + " is already registered.");
	}

	behaviours_[behaviourName] = std::make_unique<T>();
}


#endif // end of __SCRIPTING_MANAGER__