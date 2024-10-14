/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		lua_helper.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for loading Lua scripts and
			registering them with the scripting manager. This file also handle bindings to
			allow Lua to interface with C++ functions namely SystemServices.
\log		14/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __LUA_HELPER__ 
#define __LUA_HELPER__

//===================//
//  HEADERS
//===================//

// Reference to the scripting manager
#include "../scripting_manager.hpp"

// Provides the services system class for easy access
#include "../../Systems/system_services.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	struct LuaScriptLoader
	{
		// Inline defined file path to the scripts
		inline static std::string const scriptFilePath{ "Assets/Scripts/" };

		// Loads all the Lua files based on the scriptFilePath and register it 
		// in the scripting manager. Returns true if all lua scripts are loaded 
		// successfully, false otherwise
		static bool Load(ScriptingManager& manager);
	};

	struct LuaScriptBinder
	{
		// Setup the bindings to allow Lua to interface with C++ functions
		static void Setup(sol::state& luaInterpretor, SystemServices& services);
	};
}

#endif // end of __LUA_HELPER__