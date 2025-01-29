/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		logic_system.hpp
@author  	Kok Rui Huang (ruihuang.kok@digipen.edu)
@brief    	This file contains the definitions for the Logic System. This system will
			handle the registeration, starting and update for behaviours of objects.
@log		12/10/2024 - Created file
			13/01/25 - Clear global data on initialise and stop
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "logic_system.hpp"

//===================//
//  DEFINITION
//===================//

void Engine::LogicSystem::Initialise()
{
	COMPONENT_MANAGER.RegisterComponent<LogicComponent>("LogicComponent");
	COMPONENT_MANAGER.RegisterComponent<DataComponent>("DataComponent");
	
	SCRIPT_MANAGER.ClearAllData();

	// Trigger Start() for all logic components when game starts
	EventCallbackIdentifier onGameStateChange = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
		{
			auto& data = context.GetContext<EventType::OnGameStateChange>();

			if (data != static_cast<char>(GameState::Playing) &&
				data != static_cast<char>(GameState::Stopped)) return;

			// reset global data on stop
			if (data == static_cast<char>(GameState::Stopped)) SCRIPT_MANAGER.ClearAllData();

			for (size_t identifier : COMPONENT_MANAGER.GetComponentPool<LogicComponent>().GetAllActiveObjectIndexes())
			{
				LogicComponent& component = GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(identifier);

				if (component.behaviour.empty() || SCRIPT_MANAGER.IsBehaviourRegistered(component.behaviour) == false)
				{
					continue;
				}

				if (data == static_cast<char>(GameState::Playing))
				{
					SCRIPT_MANAGER.CallBehaviour(identifier, component.behaviour, BehaviourFunctionType::Start);
					component.SetNewStartFlag(false);
				}
				else if (data == static_cast<char>(GameState::Stopped))
				{
					SCRIPT_MANAGER.CallBehaviour(identifier, component.behaviour, BehaviourFunctionType::Exit);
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

				if (component.behaviour.empty() || SCRIPT_MANAGER.IsBehaviourRegistered(component.behaviour))
				{
					component.SetNewStartFlag(true);
					return;
				}

				SCRIPT_MANAGER.CallBehaviour(data.second, component.behaviour, BehaviourFunctionType::Start);
				component.SetNewStartFlag(false);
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

				if (component.behaviour.empty() || SCRIPT_MANAGER.IsBehaviourRegistered(component.behaviour))
				{
					return;
				}

				SCRIPT_MANAGER.CallBehaviour(data.second, component.behaviour, BehaviourFunctionType::Exit);
			}
		});
	EVENT_MANAGER.Subscribe<EventType::OnRemoveComponent>(onRemoveComponentID);

	// Ensure Start is properly called on object instances at run time
	EventCallbackIdentifier onAddGameObject = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
		{
			if (SCENE_MANAGER.GetCurrentGameState() != GameState::Playing) return;
			auto& data = context.GetContext<EventType::AddObject>();
			if (GAME_OBJECT_MANAGER.IsComponentActive<LogicComponent>(data))
			{
				GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(data).SetNewStartFlag(true);
			}
		});
	EVENT_MANAGER.Subscribe<EventType::AddObject>(onAddGameObject);
	
	// Ensure Exit is properly called on object destroy at run time
	EventCallbackIdentifier onDestroyGameObject = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
		{
			if (SCENE_MANAGER.GetCurrentGameState() != GameState::Playing) return;
			auto& data = context.GetContext<EventType::RemoveObject>();
			if (GAME_OBJECT_MANAGER.IsComponentActive<LogicComponent>(data))
			{
				std::string behaviour = GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(data).behaviour;
				SCRIPT_MANAGER.CallBehaviour(data, behaviour, BehaviourFunctionType::Exit);
			}
		});
	EVENT_MANAGER.Subscribe<EventType::RemoveObject>(onDestroyGameObject);
}

void Engine::LogicSystem::Update()
{
	for (int x = 0; x < Window::GLFWApplication::fixedTimeSteps; ++x)
	{
		for (size_t identifier : COMPONENT_MANAGER.GetComponentPool<LogicComponent>().GetAllActiveObjectIndexes())
		{
			//if (GAME_OBJECT_MANAGER.IsGameObjectActive(identifier) == false) continue;

			LogicComponent& component = GAME_OBJECT_MANAGER.GetComponent<LogicComponent>(identifier);

			if (component.behaviour.empty() || SCRIPT_MANAGER.IsBehaviourRegistered(component.behaviour) == false)
			{
				continue;
			}

			// If the flag is set due to add component on run time, call Start() instead
			if (component.newStartFlag == true)
			{
				SCRIPT_MANAGER.CallBehaviour(identifier, component.behaviour, BehaviourFunctionType::Start);
				component.prevBehaviour = component.behaviour;
				component.newStartFlag = false;
			}
			else
			{
				if (component.prevBehaviour == component.behaviour)
				{
					SCRIPT_MANAGER.CallBehaviour(identifier, component.behaviour, BehaviourFunctionType::Update);
				}
				else if (component.prevBehaviour == "")
				{
					component.prevBehaviour = component.behaviour;
					SCRIPT_MANAGER.CallBehaviour(identifier, component.behaviour, BehaviourFunctionType::Update);
				}
				else if (component.prevBehaviour != component.behaviour)
				{
					SCRIPT_MANAGER.CallBehaviour(identifier, component.prevBehaviour, BehaviourFunctionType::Exit);
					SCRIPT_MANAGER.CallBehaviour(identifier, component.behaviour, BehaviourFunctionType::Start);
					component.prevBehaviour = component.behaviour;
				}
			}
		}
	}
}

void Engine::LogicSystem::Terminate()
{
	
}