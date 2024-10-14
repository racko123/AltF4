/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		cpp_helper.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for loading native C++ scripts and
			registering them with the scripting manager.
\log		14/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __CPP_HELPER__ 
#define __CPP_HELPER__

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
	struct CppScriptLoader
	{
		// loads all the C++ files defined in this function and register it in the scripting
		// manager 
		static void Load(SystemServices& services, ScriptingManager& manager);
	};
}

#endif // end of __CPP_HELPER__