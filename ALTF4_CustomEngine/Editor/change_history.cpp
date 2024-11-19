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
	State newState
	{
		index,
		type,
		gameEngine_.GetGameObjectManager().GetLayersFromGameObject(index),
		nlohmann::ordered_json()
	};

	gameEngine_.GetSerialiseManager().GameObjectToJson(index, newState.jsonFile);

	if (type == ChangeType::CreateGameObject ||
		type == ChangeType::DestroyGameObject)
	{
		std::cout << "current state updated" << std::endl;
		backlog.push(newState);
		frontlog = std::stack<State>();
		return;
	}

	if (isCurrentStateSet == false)
	{
		currentState = newState;
		isCurrentStateSet = true;
		return;
	}

	if (newState.jsonFile == currentState.jsonFile)
	{
		return;
	}

	if (newState.index != currentState.index)
	{
		currentState = newState;
		return;
	}

	backlog.push(currentState);
	frontlog = std::stack<State>();
	currentState = newState;
	std::cout << "current state updated" << std::endl;
}

bool Editor::ChangeHistory::UndoChange()
{
	if (backlog.empty() == true)
	{
		Window::Console::Log("Cannot undo anymore");
		return false;
	}

	State nextState = backlog.top();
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
				nextState.index = gameObject;
			}

			frontlog.push(currentState);
			break;
		}
		case ChangeType::CreateGameObject:
			if (nextState.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(nextState.index);
			}

			frontlog.push(nextState);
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
				nextState.index = gameObject;
			}

			frontlog.push(nextState);
			break;
		}
	}

	currentState = nextState;
	backlog.pop();
	return true;
}

bool Editor::ChangeHistory::RedoChange()
{
	if (frontlog.empty() == true)
	{
		Window::Console::Log("Cannot redo anymore");
		return false;
	}

	State nextState = frontlog.top();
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
				nextState.index = gameObject;
			}

			backlog.push(currentState);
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
				nextState.index = gameObject;
			}

			backlog.push(nextState);
			break;

		case ChangeType::DestroyGameObject:
		{
			if (nextState.index != SIZE_MAX)
			{
				gameEngine_.GetGameObjectManager().DestroyGameObject(nextState.index);
			}	

			backlog.push(nextState);
			break;
		}
	}

	currentState = nextState;
	frontlog.pop();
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