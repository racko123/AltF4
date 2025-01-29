/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		scripting_manager.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the ScriptManager class, which is
			responsible for managing c++ and lua scripts within the engine.
\log		11/09/24 - Created file
            24/11/24 - Added extern calls
			13/01/25 - Added global data table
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

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	// Handle for the functions of the Behaviour interface
	enum class BehaviourFunctionType : char
	{
		Start,
		Update,
		Exit
	};

	// forward declartion of SystemServices
	// Since Scripting Manager is part of System Services, we will use a forward declaration
	// to ensure there are no circular dependencies. Note that 2 helper class cpp_helper and
	// lua_helper are static classes that will resolve any dependencies for SystemServices
	class SystemServices;

	class ScriptingManager
	{	
		public:
			// data consists of either a string or a number
			using GenericData = std::variant<std::string, double>;

			// Loads and registers C++ scripts to the manager
			void LoadCppScripts(SystemServices& services);

			// Loads and registers Lua scripts to the manager
			// If the Lua script is already registered, it will be replaced instead
			// Returns true if all lua scripts are loaded successfully, false otherwise
			bool LoadLuaScripts();

			// Set up bindings to interface Lua scripts with C++ functions
			void SetupLuaBindings(SystemServices& services);
			
			// Register C++ behaviour
			template<typename T>
			void RegisterCppBehaviour(std::string const& behaviourName, SystemServices& services);

			// Register Lua behaviour
			void RegisterLuaBehaviour(std::string const& behaviourName, std::string const& path);

			// Returns true if the behaviour is already reigstered
			bool IsBehaviourRegistered(std::string const& behaviourName);

			// Search for the behaviour and call the function of the given type for the identifier
			void CallBehaviour(size_t identifier, std::string const& behaviourName, BehaviourFunctionType type);

			// Return the vector of script names that can be assigned
			std::vector<std::string> const& GetScriptNames() const;

			// Calls a function from a behaviour in the global namespace stored in the lua state
			void CallExtern(std::string const& behaviourName, std::string const& functionName, size_t identifier);
			
			// Calls a function with parameters from a behaviour in the global namespace stored in the lua state
			void CallExternWithParams(std::string const& behaviourName, std::string const& functionName, size_t identifier, sol::table params);

			// Returns a reference to the lua interpretor
			sol::state& GetLuaInterpretor();

			// Gets the value associated with the given key
			GenericData GetData(std::string const& key);

			// Checks if the data exist in the data map
			bool DataExist(std::string const& key);

			// Edits the value associated with the given key, or adds the key-value pair if the key does not exist
			void SetData(std::string const& key, GenericData const& value);

			// Clears all key-value pairs from the data map
			void ClearAllData();

			// Clear all behaviours
			void Clear();

			// Special flag that handles specific pauses with some systems
			bool isInGameStatePaused = false;

		private:
			// Lua interpreter for dynamic scripting
			sol::state luaInterpretor_;

			// Names for all scripts loaded (Both C++ and Lua)
			std::vector<std::string> scriptNames_;

			// Container for storing unique pointers to behaviours
			std::unordered_map<std::string, std::unique_ptr<Behaviour>> behaviours_;

			// Container for storing a map of data	
			std::map<std::string, GenericData> dataMap_;
	};
}

//===================//
//  DEFINITIONS
//===================//

template<typename T>
void Engine::ScriptingManager::RegisterCppBehaviour(std::string const& behaviourName, SystemServices& services)
{
	static_assert(std::is_base_of<Behaviour, T>::value, "T must be derived from Behaviour");

	if (behaviours_.find(behaviourName) != behaviours_.end())
	{
		THROW_ERROR("Referenced behaviour " + behaviourName + " is already registered.");
	}

	scriptNames_.push_back(behaviourName);
	behaviours_[behaviourName] = std::make_unique<T>(services);
}


#endif // end of __SCRIPTING_MANAGER__