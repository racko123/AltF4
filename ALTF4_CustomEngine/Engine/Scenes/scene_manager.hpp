/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		scene_manager.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of the scene manager to handle the saving and
			loading of scenes.
\log		11/10/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __SCENE_MANAGER__ 
#define __SCENE_MANAGER__

//===================//
//	HEADER
//===================//

// Reference to the game object manager
#include "../Objects/game_object_manager.hpp"

// Reference to the serialiser
#include "../Serialisation/serialise_manager.hpp"

// Reference to GLFW Application
#include "../../Window/Application/glfw_application.hpp"

//===================//
//	DECLARATIONS
//===================//

namespace Engine
{
	enum class GameState : char
	{
		Playing,
		Paused,
		Stopped
	};

	class SceneManager
	{
		public:
			// Parameterised constructor to handle dependencies
			SceneManager(GameObjectManager& gameObjectManager, SerialiseManager& serialiseManager, EventManager& eventManager)
				: previousScene(), currentScene(), currentGameState(GameState::Stopped),
				gameObjectManager_(gameObjectManager), serialiseManager_(serialiseManager),
				eventManager_(eventManager) {}

			// Set the scene to load
			void SetScene(std::string scene);

			// Save the current scene
			void SaveScene();

			// Load the current scene
			void LoadScene();

			// Hard coded level for m1 rubric
			void LoadStressTestLevel();
			
			// Return the previous scene name
			std::string const& GetPreviousSceneName() const { return previousScene; }

			// Set a new name for current scene
			void SetCurrentSceneName(std::string const& newName) { currentScene = newName; }

			// Return the current scene name
			std::string const& GetCurrentSceneName() const { return currentScene; }

			// Set the game state
			void SetGameState(GameState newGameState, bool triggerEvent = true) 
			{ 
				if (triggerEvent)
				{
					eventManager_.Trigger<EventType::OnGameStateChange>(static_cast<char>(newGameState));
				}
				currentGameState = newGameState; 
			}

			// Return the current game state
			GameState GetCurrentGameState() const { return currentGameState; }

		private:
			std::string previousScene;
			std::string currentScene;

			GameState currentGameState;

			GameObjectManager& gameObjectManager_;
			SerialiseManager& serialiseManager_;
			EventManager& eventManager_;
	};
}
#endif // end of __SCENE_MANAGER__