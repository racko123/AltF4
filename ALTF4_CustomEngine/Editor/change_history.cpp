/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		change_history.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains definitions of the Change History class that tracks the
			history of changes by the editor. This allows the user to undo and redo
			changes as needed.
\log		18/11/24 - Create file
*/
//========================================================================================//

//===================//
//	HEADER
//===================//

// Main header
#include "change_history.hpp"

//===================//
//	DEFINITIONS
//===================//

Editor::ChangeHistory::ChangeHistory(Engine::GameEngine& engine) : gameEngine_(engine)
{

}

void Editor::ChangeHistory::RecordState(size_t index, ChangeType type)
{
	// Serialise the state that is recorded
	State newState
	{
		index,
		type,
		gameEngine_.GetGameObjectManager().GetLayersFromGameObject(index),
		nlohmann::ordered_json()
	};
	gameEngine_.GetSerialiseManager().GameObjectToJson(index, newState.jsonFile);

	switch (type)
	{
		case ChangeType::CreateGameObject:
			// push the state that represents the game object before creation
			backlog.push_back(newState);
			break;

		case ChangeType::DestroyGameObject:
			// push the state that represents the game object before destruction
			backlog.push_back(newState);
			break;

		case ChangeType::UpdateComponent:
			// check if there is a state to make a comparison
			if (isCurrentStateSet == false)
			{
				currentState = newState;
				isCurrentStateSet = true;
				return;
			}
			
			// check if the comparison is made on the same object
			if (newState.index != currentState.index)
			{
				currentState = newState;
				return;
			}

			// check if there is a change
			if (newState.jsonFile == currentState.jsonFile)
			{
				return;
			}

			// push the state before the change
			backlog.push_back(currentState);
			// set the current state to the new state
			currentState = newState;
			break;

	}
	
	// since a change is made, all front logs are discarded
	frontlog.clear();
}

bool Editor::ChangeHistory::UndoChange()
{
	if (backlog.empty() == true)
	{
		Window::Console::Log("Cannot undo anymore");
		return false;
	}

	State nextState = backlog.back();
	switch (nextState.type)
	{
		case ChangeType::UpdateComponent:
		{
			if (nextState.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(nextState.index);
			}

			if (nextState.jsonFile.empty() == false)
			{
				size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(nextState.jsonFile);
				for (std::string const& layerName : nextState.layers)
				{
					gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
				}

				for (State& state : frontlog)
				{
					if (state.index == nextState.index) state.index = gameObject;
				}
				nextState.index = gameObject;
			}

			frontlog.push_back(currentState);
			break;
		}
		case ChangeType::CreateGameObject:
			if (nextState.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(nextState.index);
			}
			frontlog.push_back(nextState);
			break;

		case ChangeType::DestroyGameObject:
		{
			if (nextState.jsonFile.empty() == false)
			{
				size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(nextState.jsonFile);
				for (std::string const& layerName : nextState.layers)
				{
					gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
				}

				for (State& state : frontlog)
				{
					if (state.index == nextState.index) state.index = gameObject;
				}
				nextState.index = gameObject;
			}

			frontlog.push_back(nextState);
			break;
		}
	}

	currentState = nextState;
	backlog.pop_back();
	return true;
}

bool Editor::ChangeHistory::RedoChange()
{
	if (frontlog.empty() == true)
	{
		Window::Console::Log("Cannot redo anymore");
		return false;
	}

	State nextState = frontlog.back();

	switch (nextState.type)
	{
		case ChangeType::UpdateComponent:
		{
			if (nextState.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(nextState.index);
			}

			if (nextState.jsonFile.empty() == false)
			{
				size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(nextState.jsonFile);
				for (std::string const& layerName : nextState.layers)
				{
					gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
				}

				for (State& state : frontlog)
				{
					if (state.index == nextState.index) state.index = gameObject;
				}
				nextState.index = gameObject;
			}

			backlog.push_back(currentState);
			break;
		}

		case ChangeType::CreateGameObject:
			if (nextState.jsonFile.empty() == false)
			{
				size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(nextState.jsonFile);
				for (std::string const& layerName : nextState.layers)
				{
					gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
				}

				for (State& state : frontlog)
				{
					if (state.index == nextState.index) state.index = gameObject;
				}
				nextState.index = gameObject;
			}
			
			backlog.push_back(nextState);
			break;

		case ChangeType::DestroyGameObject:
		{
			if (nextState.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(nextState.index);
			}	

			backlog.push_back(nextState);
			break;
		}
	}

	currentState = nextState;
	frontlog.pop_back();
	return true;
}

void Editor::ChangeHistory::ApplyState(State& state)
{
	switch (state.type)
	{
		case ChangeType::UpdateComponent:
		{
			if (state.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(state.index);
			}

			if (state.jsonFile.empty() == false)
			{
				size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(state.jsonFile);
				for (std::string const& layerName : state.layers)
				{
					gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
				}
				state.index = gameObject;
			}
			break;
		}
		case ChangeType::CreateGameObject:
			if (state.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(state.index);
			}
			break;

		case ChangeType::DestroyGameObject:
		{
			if (state.jsonFile.empty() == false)
			{
				size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(state.jsonFile);
				for (std::string const& layerName : state.layers)
				{
					gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
				}
				state.index = gameObject;
			}
			break;
		}
	}
}