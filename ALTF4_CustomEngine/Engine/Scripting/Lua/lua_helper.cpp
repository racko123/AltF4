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

#include "../../Systems/Physics/physics_system.hpp"
#include "../../Systems/Physics/forces_system.hpp"
#include "../../Systems/Physics/forces_component.hpp"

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

	//===================//
	//  VECTOR 2D
	//===================//

	luaInterpretor.new_usertype<Vector2D>(
		// Vector2D has a default constructor and a parameterised contructor
		"Vector2D", sol::no_constructor, //sol::constructors<Vector2D(), Vector2D(float, float)>(),
		// Variables for Vector2D
		"x", &Vector2D::x,
		"y", &Vector2D::y,
		// Operator overloads for Vector2D
		sol::meta_function::addition, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator+),
		sol::meta_function::subtraction, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator-),
		sol::meta_function::multiplication, static_cast<Vector2D(*)(Vector2D const&, float)>(operator*),
		sol::meta_function::division, static_cast<Vector2D(*)(Vector2D const&, float)>(operator/)
	);
	luaInterpretor.set_function("CreateVector2D", [](){ return Vector2D(); });
	luaInterpretor.set_function("CreateVector2D", [](float x, float y) { return Vector2D(x, y); });

	//===================//
	//  TRANSFORM CMP
	//===================//

	luaInterpretor.new_usertype<TransformComponent>(
		// TransformComponent is not allowed to be constructed
		"TransformComponent", sol::no_constructor,
		// Variables for TransformComponent
		"position", &TransformComponent::position,
		"rotation", &TransformComponent::rotation,
		"scale", &TransformComponent::scale
	);

	// Get Transform function
	luaInterpretor.set_function("GetTransform", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<TransformComponent>(identifier);
		});

	//===================//
	//  FORCES CMP
	//===================//
	luaInterpretor.new_usertype<ForcesComponent>(
		// ForcesComponent is not allowed to be constructed
		"ForcesComponent", sol::no_constructor
	);

	// Get Forces function
	luaInterpretor.set_function("GetForces", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<ForcesComponent>(identifier);
		});

	// Forces functions
	luaInterpretor.set_function("ActivateForces", &ActivateForces);	//activate ALL forces
	luaInterpretor.set_function("ClearForces", &ClearForces);		//clears ALL forces

	luaInterpretor.set_function("AddForce", []						//adds a force
	(ForcesComponent& forcesComponent, Vector2D& direction, float magnitude, float lifetime)
	{ forcesComponent.AddForce(direction, magnitude, lifetime); });


	//===================//
	//  PHYSICS CMP
	//===================//

	luaInterpretor.new_usertype<PhysicsComponent>(
		// PhysicsComponent is not allowed to be constructed
		"PhysicsComponent", sol::no_constructor,
		// Variables for PhysicsComponent
		//"frictionFactor", &PhysicsComponent::frictionFactor,
		"isUsingExternalForces", &PhysicsComponent::isUsingExternalForces,
		"mass", &PhysicsComponent::mass,
		"velocity", &PhysicsComponent::velocity
	);

	// Apply force function
	//luaInterpretor.set_function("AddForce", &ApplyForces);

	// Get Physics function
	luaInterpretor.set_function("GetPhysics", [&services](size_t identifier)
		{
			return &services.GetGameObjectManager().GetComponent<PhysicsComponent>(identifier);
		});

	//===================//
	//  OTHER
	//===================//

	luaInterpretor.set_function("FindObject", [&services](std::string const& name)
		{
			return services.GetGameObjectManager().FindGameObjectByName(name);
		});

	luaInterpretor.set_function("DeltaTime", []()
		{
			return static_cast<float>(Window::GLFWApplication::deltaTime);
		});

	
}