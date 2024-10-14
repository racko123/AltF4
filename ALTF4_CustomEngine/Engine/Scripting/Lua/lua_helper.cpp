/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		lua_helper.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for loading Lua scripts and
			registering them with the scripting manager. This file also handle bindings to
			allow Lua to interface with C++ functions namely SystemServices.
\log		14/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "lua_helper.hpp"

//===================//
//  DEFINTIIONS
//===================//

bool Engine::LuaScriptLoader::Load(ScriptingManager& manager)
{
	try
	{
		for (auto& entry : std::filesystem::directory_iterator(scriptFilePath))
		{
			if (entry.path().extension() == ".lua")
			{
				std::string fileName = entry.path().filename().string();
				std::string behaviourName = fileName.substr(0, fileName.find_last_of('.'));
				manager.RegisterLuaBehaviour(behaviourName, entry.path().string());
			}
		}

		return true;
	}
	catch (std::exception const& exception)
	{
		Window::Console::Log(exception.what());
		return false;
	}
}

void Engine::LuaScriptBinder::Setup(sol::state& luaInterpretor, SystemServices& services)
{
	// Initialise Lua
	luaInterpretor.open_libraries(sol::lib::base, sol::lib::math);

	luaInterpretor.set_function("Log", &Window::Console::Log);

	luaInterpretor.new_usertype<Vector2D>(
		"Vector2D", sol::no_constructor,
		"x", &Vector2D::x,
		"y", &Vector2D::y,
		sol::meta_function::addition, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator+),
		sol::meta_function::subtraction, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator-),
		sol::meta_function::multiplication, static_cast<Vector2D(*)(Vector2D const&, float)>(operator*),
		sol::meta_function::division, static_cast<Vector2D(*)(Vector2D const&, float)>(operator/)
	);

	luaInterpretor.new_usertype<TransformComponent>(
		"TransformComponent", sol::no_constructor,
		"position", &TransformComponent::position,
		"rotation", &TransformComponent::rotation,
		"scale", &TransformComponent::scale
	);

	luaInterpretor.set_function("FindObject", [&services](std::string const& name)
		{
			return services.GetGameObjectManager().FindGameObjectByName(name);
		});

	luaInterpretor.set_function("DeltaTime", []()
		{
			return static_cast<float>(Window::GLFWApplication::deltaTime);
		});

	luaInterpretor.set_function("GetTransform", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<TransformComponent>(identifier);
		});
}