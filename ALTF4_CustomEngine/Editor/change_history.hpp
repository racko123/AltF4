/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		change_history.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of the Change History class that tracks the
			history of changes by the editor. This allows the user to undo and redo
			changes as needed.
\log		18/11/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __CHANGE_HISTORY__ 
#define __CHANGE_HISTORY__

//===================//
//	HEADER
//===================//

// Include precompiled header for core engine
#include "../Engine/core_engine.hpp"

//===================//
//	DECLARATIONS
//===================//

namespace Editor
{
	enum class ChangeType
	{
		Transformation,
		CreateGameObject,
		DestroyGameObject
	};

	struct State
	{
		size_t index;
		
		ChangeType type;
		Vector2D position;
		float rotation;
		Vector2D scale;

		nlohmann::ordered_json jsonFile;

		bool operator==(State const& rhs)
		{
			return (position.x == rhs.position.x &&
				position.y == rhs.position.y &&
				rotation == rhs.rotation &&
				scale.x == rhs.scale.x &&
				scale.y == rhs.scale.y);
		}
	};

	class ChangeHistory
	{
		public:
			ChangeHistory(Engine::GameEngine& engine) : gameEngine_(engine) 
			{
				
			}

			void RecordState(size_t index, ChangeType type = ChangeType::Transformation)
			{
				if (type == ChangeType::CreateGameObject ||
					type == ChangeType::DestroyGameObject)
				{
					State newState{ index, type, Vector2D(), 0, Vector2D(), nlohmann::ordered_json()};
					gameEngine_.GetSerialiseManager().GameObjectToJson(index, newState.jsonFile);
					backlog.push(newState);
					isCurrentStateSet = false;
					return;
				}

				if (gameEngine_.GetGameObjectManager().IsGameObjectActive(index) == false ||
					gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TransformComponent>(index) == false)
				{
					return;
				}

				Engine::TransformComponent& tf = gameEngine_.GetGameObjectManager().GetComponent<Engine::TransformComponent>(index);

				State newState{ index, type, tf.position, tf.rotation, tf.scale, nlohmann::ordered_json() };

				if (isCurrentStateSet == false)
				{
					currentState = newState;
					isCurrentStateSet = true;
					return;
				}

				if (newState == currentState)
				{
					return;
				}

				if (newState.index != currentState.index)
				{
					currentState = newState;
					return;
				}

				backlog.push(currentState);
				currentState = newState;
			}

			bool UndoChange()
			{
				if (backlog.empty() == true)
				{
					Window::Console::Log("Cannot undo anymore");
					return false;
				}

				currentState = backlog.top();
				ApplyState(currentState);
				backlog.pop();
				return true;
			}

			void ApplyState(State const& state)
			{
				switch (state.type)
				{
					case ChangeType::Transformation:
					{
						if (gameEngine_.GetGameObjectManager().IsGameObjectActive(state.index) == false ||
							gameEngine_.GetGameObjectManager().IsComponentActive<Engine::TransformComponent>(state.index) == false)
						{
							Window::Console::Log("Failed to apply state");
							return;
						}

						Engine::TransformComponent& tf = gameEngine_.GetGameObjectManager().
							GetComponent<Engine::TransformComponent>(state.index);
						tf.position = state.position;
						tf.rotation = state.rotation;
						tf.scale = state.scale;
						break;
					}

					case ChangeType::CreateGameObject:
						gameEngine_.GetGameObjectManager().DestroyGameObject(state.index);
						break;

					case ChangeType::DestroyGameObject:
						size_t gameObject = gameEngine_.GetSerialiseManager().JsonToGameObject(state.jsonFile);
						gameEngine_.GetGameObjectManager().AddGameObjectToLayer(gameObject, "DefaultLayer");
						break;
				}
				
			}

		private:
			// Game Engine reference
			Engine::GameEngine& gameEngine_;
			
			// Stack
			bool isCurrentStateSet = false;
			State currentState;
			std::stack<State> backlog;
	};
}

#endif // end of __CHANGE_HISTORY__