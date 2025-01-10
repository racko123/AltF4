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
	// Encapsulate the current state
	State newState
	{
		type,
		index,
		index,	
		gameEngine_.GetGameObjectManager().GetLayersFromGameObject(index),
		nlohmann::ordered_json()
	};
	gameEngine_.GetSerialiseManager().GameObjectToJson(index, newState.jsonFile);

	// set a point of comparison
	if (isPreviousStateSet_ == false)
	{
		isPreviousStateSet_ = true;
		prevState_ = newState;
		return;
	}

	switch (type)
	{
		case ChangeType::UpdateGameObject:
		{
			// check if we are comparing the same file
			if (prevState_.index != newState.index)
			{
				prevState_ = newState;
				return;
			}

			// no changes are found
			if (prevState_.jsonFile == newState.jsonFile)
			{
				return;
			}

			// push the previous state onto the stack
			backLogs_.push_back(prevState_);
			prevState_ = newState;
			break;
		}

		case ChangeType::CreateGameObject:
		case ChangeType::DestroyGameObject:
		{
			// if changes are found
			//if (prevState_.jsonFile != newState.jsonFile)
			//{
			//	backLogs_.push_back(prevState_);;
			//}

			// push the new state onto the stack
			backLogs_.push_back(newState);
			break;
		}
	}
}

void Editor::ChangeHistory::ClearLogs()
{
	isPreviousStateSet_ = false;
	backLogs_.clear();
	frontLogs_.clear();
}

bool Editor::ChangeHistory::UndoChange()
{
	if (backLogs_.empty() == true)
	{
		Window::Console::Log("Cannot undo anymore");
		return false;
	}

	State stateToApply = backLogs_.back();

	switch (stateToApply.type)
	{
		case ChangeType::UpdateGameObject:
		{
			// create and replace
			gameEngine_.GetGameObjectManager().DestroyGameObject(stateToApply.index);
			size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(stateToApply.jsonFile);

			for (std::string const& layerName : stateToApply.layers)
			{
				gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
			}

			// ensure the referenced index is to the new game object
			for (State& state : backLogs_)
			{
				if (state.recordedIndex == stateToApply.recordedIndex) state.index = gameObject;
			}

			stateToApply.index = gameObject;
			break;
		}

		case ChangeType::CreateGameObject:
		{
			// destroy the game object to reverse the process
			gameEngine_.GetGameObjectManager().DestroyGameObject(stateToApply.index);
			break;
		}

		case ChangeType::DestroyGameObject:
		{
			// create the game object to reverse the process
			size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(stateToApply.jsonFile);

			for (std::string const& layerName : stateToApply.layers)
			{
				gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
			}

			// ensure the referenced index is to the new game object
			for (State& state : backLogs_)
			{
				if (state.recordedIndex == stateToApply.recordedIndex) state.index = gameObject;
			}

			stateToApply.index = gameObject;
			break;
		}		
	}

	backLogs_.pop_back();
	frontLogs_.push_back(stateToApply);
	isPreviousStateSet_ = false;
	return true;
}

bool Editor::ChangeHistory::RedoChange()
{
	if (frontLogs_.empty())
    {
        Window::Console::Log("Cannot redo anymore");
        return false;
    }

    State stateToApply = frontLogs_.back();

    switch (stateToApply.type)
    {
        case ChangeType::UpdateGameObject:
        {
            gameEngine_.GetGameObjectManager().DestroyGameObject(stateToApply.index);
            size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(stateToApply.jsonFile);

            for (std::string const& layerName : stateToApply.layers)
            {
                gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
            }

            for (State& state : frontLogs_)
            {
                if (state.recordedIndex == stateToApply.recordedIndex) state.index = gameObject;
            }

			stateToApply.index = gameObject;
            break;
        }

        case ChangeType::CreateGameObject:
        {
            size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(stateToApply.jsonFile);

            for (std::string const& layerName : stateToApply.layers)
            {
                gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, layerName);
            }

			stateToApply.index = gameObject;
            break;
        }

        case ChangeType::DestroyGameObject:
        {
            gameEngine_.GetGameObjectManager().DestroyGameObject(stateToApply.index);
            break;
        }
    }

    frontLogs_.pop_back();
    backLogs_.push_back(stateToApply);
    return true;
}