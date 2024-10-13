/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		logic_system.hpp
@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
@brief    	This file contains the definitions for the Logic System. This system will
			handle the registeration, starting and update for behaviours of objects.
@log		12/10/2024 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "logic_system.hpp"
#include "enemy_behaviour.hpp"

//===================//
//  DEFINITION
//===================//

void Engine::LogicSystem::RegisterScript(std::string const& behaviourName, std::string const& path)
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

	if (luaObject["Start"].valid() == false ||
		luaObject["Update"].valid() == false ||
		luaObject["Exit"].valid() == false)
	{
		THROW_ERROR("Invalid Lua Behaviour methods: " + path + " | " + behaviourName);
	}

	auto it = behaviours_.find(behaviourName);
	if (it != behaviours_.end())
	{
		LuaBehaviour* lua = static_cast<LuaBehaviour*>(it->second.get());
		lua->luaObject_ = luaObject;
		return;
	}

	behaviours_[behaviourName] = std::make_unique<LuaBehaviour>(luaInterpretor_, luaObject, services_);
	Window::Console::Log("Loaded Lua Script: " + behaviourName);
}

void Engine::LogicSystem::LoadScripts()
{
	RegisterScript("MyBehaviour", "Assets/Scripts/my_behaviour.lua");
}

void Engine::LogicSystem::UnloadScripts()
{
	// None
}

void Engine::LogicSystem::Initialise()
{
	COMPONENT_MANAGER.RegisterComponent<LogicComponent>("LogicComponent");
	RegisterBehaviour<PlayerBehaviour>("Player");
	RegisterBehaviour<EnemyBehaviour>("Enemy");

	// Trigger Start() for all logic components when game starts
	EventCallbackIdentifier onGameStateChange = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
		{
			auto& data = context.GetContext<EventType::OnGameStateChange>();
			
			if (data == static_cast<char>(GameState::Playing)) LoadScripts();
			else if (data == static_cast<char>(GameState::Stopped)) UnloadScripts();
			else return;

			for (size_t identifier : COMPONENT_MANAGER.GetComponentPool<LogicComponent>().GetAllActiveObjectIndexes())
			{
				LogicComponent& component = GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(identifier);

				if (component.behaviour.empty() || behaviours_.find(component.behaviour) == behaviours_.end())
				{
					continue;
				}

				if (data == static_cast<char>(GameState::Playing))
				{
					behaviours_[component.behaviour]->Start(identifier);
				}
				else if (data == static_cast<char>(GameState::Stopped))
				{
					behaviours_[component.behaviour]->Exit(identifier);
					component.SetNewStartFlag(false);
				}
			}
		});
	EVENT_MANAGER.Subscribe<EventType::OnGameStateChange>(onGameStateChange);

	// Trigger Start() whenever LogicComponent is added to an object while playing
	EventCallbackIdentifier onAddComponentID = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
		{
			auto& data = context.GetContext<EventType::OnAddComponent>();
			if (data.first == "LogicComponent" && SCENE_MANAGER.GetCurrentGameState() == GameState::Playing)
			{
				LogicComponent& component = GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(data.second);

				if (component.behaviour.empty() || behaviours_.find(component.behaviour) == behaviours_.end())
				{
					component.SetNewStartFlag(true);
					return;
				}

				behaviours_[component.behaviour]->Start(data.second);
			}
		});
	EVENT_MANAGER.Subscribe<EventType::OnAddComponent>(onAddComponentID);

	// Trigger Exit() whenever LogicComponent is added to an object while playing
	EventCallbackIdentifier onRemoveComponentID = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
		{
			auto& data = context.GetContext<EventType::OnAddComponent>();
			if (data.first == "LogicComponent" && SCENE_MANAGER.GetCurrentGameState() == GameState::Playing)
			{
				LogicComponent& component = GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(data.second);

				if (component.behaviour.empty() || behaviours_.find(component.behaviour) == behaviours_.end())
				{
					return;
				}

				behaviours_[component.behaviour]->Exit(data.second);
			}
		});
	EVENT_MANAGER.Subscribe<EventType::OnRemoveComponent>(onRemoveComponentID);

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

	luaInterpretor_.set_function("FindObject", [this](std::string const& name)
		{
			return GAME_OBJECT_MANAGER.FindGameObjectByName(name);
		});

	luaInterpretor_.set_function("DeltaTime", [this]()
		{
			return DELTA_TIME_EXPLICIT;
		});

	luaInterpretor_.set_function("GetTransform", [this](size_t identifier)
		{ 
			return &GAME_OBJECT_MANAGER.GetComponent<TransformComponent>(identifier);
		});
}

void Engine::LogicSystem::Update()
{
	for (size_t identifier : COMPONENT_MANAGER.GetComponentPool<LogicComponent>().GetAllActiveObjectIndexes())
	{
		LogicComponent& component = GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(identifier);

		if (component.behaviour.empty() || behaviours_.find(component.behaviour) == behaviours_.end())
		{
			continue;
		}

		// If the flag is set due to add component on run time, call Start() instead
		if (component.newStartFlag == true)
		{
			behaviours_[component.behaviour]->Start(identifier);
			component.newStartFlag = false;
		}
		else
		{
			behaviours_[component.behaviour]->Update(identifier);
		}
	}
}

void Engine::LogicSystem::Terminate()
{
	behaviours_.clear();
}