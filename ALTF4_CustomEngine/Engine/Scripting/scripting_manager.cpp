/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		scripting_manager.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the defintions for the ScriptManager class, which is
			responsible for managing c++ and lua scripts within the engine.
\log		11/09/24 - Created file
			24/11/24 - Added extern calls
			13/01/25 - Added global data table functions
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "scripting_manager.hpp"

// Handle dependency for Cpp scripts
#include "Cpp/cpp_helper.hpp"

// Handle dependency for Lua scripts
#include "Lua/lua_helper.hpp"

// Provides the Lua Behaviour class
#include "Lua/lua_behaviour.hpp"

// Provides the Cpp Behaviour class
// #include "Cpp/cpp_behaviour.hpp"

//===================//
//  DEFINITIONS
//===================//

void Engine::ScriptingManager::LoadCppScripts(SystemServices& services_)
{
	// Initialise C++ Scripts
	CppScriptLoader::Load(services_, *this);
}

bool Engine::ScriptingManager::LoadLuaScripts()
{
	// Initialise Lua Scripts
	return LuaScriptLoader::Load(*this);
}

void Engine::ScriptingManager::SetupLuaBindings(SystemServices& services)
{
	// Set up Lua Script Bindings
	LuaScriptBinder::Setup(luaInterpretor_, services);
}

void Engine::ScriptingManager::RegisterLuaBehaviour(std::string const& behaviourName, std::string const& path)
{
	sol::load_result loadResult = luaInterpretor_.load_file(path);
	if (loadResult.valid() == false)
	{
		sol::error err = loadResult;
		THROW_ERROR("Failed to load Lua script: " + std::string(err.what()));
		return;
	}

	sol::table luaObject = loadResult();
	if (luaObject.valid() == false)
	{
		THROW_ERROR("Failed to retrieve Lua Behaviour: " + path + " | " + behaviourName);
	}

	Window::Console::Log("Loaded Lua Script: " + behaviourName);
	luaInterpretor_[behaviourName] = luaObject;

	// return value optimisation
	LuaBehaviour luaBehaviour;
	
	luaBehaviour.SetBehaviour(
		[this, luaObject](GameObject identifier)
		{
			sol::protected_function_result result = luaObject["Start"](luaInterpretor_, identifier);
			if (result.valid() == false)
			{
				sol::error error = result;
				Window::Console::Log("Error calling 'Start': " + std::string(error.what()));
			}
		},
		[this, luaObject](GameObject identifier)
		{
			sol::protected_function_result result = luaObject["Update"](luaInterpretor_, identifier);
			if (result.valid() == false)
			{
				sol::error error = result;
				Window::Console::Log("Error calling 'Update': " + std::string(error.what()));
			}
		},
		[this, luaObject](GameObject identifier)
		{
			sol::protected_function_result result = luaObject["Exit"](luaInterpretor_, identifier);
			if (result.valid() == false)
			{
				sol::error error = result;
				Window::Console::Log("Error calling 'Exit': " + std::string(error.what()));
			}
		}
	);

	// Add to name list if the behaviour is not registered yet
	if (behaviours_.find(behaviourName) == behaviours_.end()) 
	{
		scriptNames_.push_back(behaviourName);
	}

	behaviours_[behaviourName] = std::make_unique<LuaBehaviour>(std::move(luaBehaviour));
}

bool Engine::ScriptingManager::IsBehaviourRegistered(std::string const& behaviourName)
{
	return behaviours_.find(behaviourName) != behaviours_.end();
}

void Engine::ScriptingManager::CallBehaviour(size_t identifier, std::string const& behaviourName, BehaviourFunctionType type)
{
	if (behaviours_.find(behaviourName) == behaviours_.end())
	{
		THROW_ERROR("Attempted to call a behaviour that is not registered: " + behaviourName);
	}

	switch (type)
	{
		case BehaviourFunctionType::Start:
			behaviours_[behaviourName]->Start(identifier);
			break;

		case BehaviourFunctionType::Update:
			behaviours_[behaviourName]->Update(identifier);
			break;

		case BehaviourFunctionType::Exit:
			behaviours_[behaviourName]->Exit(identifier);
			break;
	}
}

std::vector<std::string> const& Engine::ScriptingManager::GetScriptNames() const
{
	return scriptNames_;
}

void Engine::ScriptingManager::CallExtern(std::string const& behaviourName, std::string const& functionName, size_t identifier)
{
	sol::function function = luaInterpretor_[behaviourName][functionName];

	if (luaInterpretor_[behaviourName][functionName].valid() == false) 
	{
		Window::Console::LogV("Lua function not found:", behaviourName, functionName);
		return;
	}

	sol::protected_function_result result = function(luaInterpretor_, identifier);

	if (result.valid() == false)
	{
		sol::error error = result;
		Window::Console::LogV("Error calling", behaviourName, functionName, error.what());
	}
}

void Engine::ScriptingManager::CallExternWithParams(std::string const& behaviourName, std::string const& functionName, size_t identifier, sol::table params)
{	
	if (luaInterpretor_[behaviourName][functionName].valid() == false)
	{
		Window::Console::LogV("Lua function not found:", behaviourName, functionName);
		return;
	}

	sol::function function = luaInterpretor_[behaviourName][functionName];

	sol::protected_function_result result = function(luaInterpretor_, identifier, params);

	if (result.valid() == false)
	{
		sol::error error = result;
		Window::Console::LogV("Error calling", behaviourName, functionName, error.what());
	}
}

sol::state& Engine::ScriptingManager::GetLuaInterpretor()
{
	return luaInterpretor_;
}

Engine::ScriptingManager::GenericData Engine::ScriptingManager::GetData(std::string const& key)
{
	if (dataMap_.find(key) != dataMap_.end()) 
	{
		return dataMap_[key];
	}

	// return empty just in case theres no data stored
	Window::Console::LogV("Attempted to GetData with a Key that has no data: ", key);
	return "";
}

bool Engine::ScriptingManager::DataExist(std::string const& key)
{
	return dataMap_.find(key) != dataMap_.end();
}

void Engine::ScriptingManager::SetData(std::string const& key, GenericData const& value)
{
	dataMap_[key] = value;
}

void Engine::ScriptingManager::ClearAllData()
{
	dataMap_.clear();
}

void Engine::ScriptingManager::Clear()
{
	scriptNames_.clear();
	luaInterpretor_.stack_clear();
	behaviours_.clear();
}