#include "scripting_manager.hpp"

#include "../Systems/system_services.hpp"
#include "../Systems/Transform/transform_component.hpp"

void Engine::ScriptingManager::Initialise()
{
	// Initialise C++ Scripts
	InternalScriptLoader::LoadNativeScripts(*this);
}

void Engine::ScriptingManager::SetupLuaBindings(GameObjectManager& gameObjectManager)
{
	// Initialise Lua
	luaInterpretor_.open_libraries(sol::lib::base, sol::lib::math);

	luaInterpretor_.set_function("Log", &Window::Console::Log);

	luaInterpretor_.new_usertype<Vector2D>(
		"Vector2D", sol::no_constructor,
		"x", &Vector2D::x,
		"y", &Vector2D::y,
		sol::meta_function::addition, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator+),
		sol::meta_function::subtraction, static_cast<Vector2D(*)(Vector2D const&, Vector2D const&)>(operator-),
		sol::meta_function::multiplication, static_cast<Vector2D(*)(Vector2D const&, float)>(operator*),
		sol::meta_function::division, static_cast<Vector2D(*)(Vector2D const&, float)>(operator/)
	);

	luaInterpretor_.new_usertype<TransformComponent>(
		"TransformComponent", sol::no_constructor,
		"position", &TransformComponent::position,
		"rotation", &TransformComponent::rotation,
		"scale", &TransformComponent::scale
	);

	luaInterpretor_.set_function("FindObject", [&gameObjectManager](std::string const& name)
		{
			return gameObjectManager.FindGameObjectByName(name);
		});

	luaInterpretor_.set_function("DeltaTime", []()
		{
			return static_cast<float>(Window::GLFWApplication::deltaTime);
		});

	luaInterpretor_.set_function("GetTransform", [&gameObjectManager](size_t identifier)
		{
			return &gameObjectManager.GetComponent<TransformComponent>(identifier);
		});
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

	behaviours_[behaviourName] = std::make_unique<LuaBehaviour>(std::move(luaBehaviour));
}

bool Engine::ScriptingManager::LoadLuaScripts()
{
	try
	{
		for (auto& entry : std::filesystem::directory_iterator(scriptFilePath))
		{
			if (entry.path().extension() == ".lua")
			{
				std::string fileName = entry.path().filename().string();
				std::string behaviourName = fileName.substr(0, fileName.find_last_of('.'));
				RegisterLuaBehaviour(behaviourName, entry.path().string());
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

bool Engine::ScriptingManager::IsBehaviourRegistered(std::string const& behaviourName)
{
	return behaviours_.find(behaviourName) != behaviours_.end();
}

void Engine::ScriptingManager::CallBehaviour(size_t identifier, std::string const& behaviourName, BehaviourFunctionType type)
{
	if (behaviours_.find(behaviourName) == behaviours_.end())
	{
		THROW_ERROR("Attempted to call a behaviour that is not registered");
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