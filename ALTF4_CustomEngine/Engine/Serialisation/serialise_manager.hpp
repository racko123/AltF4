/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       serialise_manager.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function declarations for the serialise manager class.
\log        29/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __SERIALISE_MANAGER__ 
#define __SERIALISE_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Headers for both lists of game objects and components
#include "../Objects/game_object_manager.hpp"
#include "../Components/component_manager.hpp"
#include "../Camera/camera_manager.hpp"

// Header for helper classes and functions
#include "../Serialisation/component_serialiser.hpp"

//===================//
//  DECLARATION
//===================//
namespace Engine
{
	class SerialiseManager
	{
		public:

			// Initialises the reference to game object manager
			SerialiseManager(GameObjectManager& gameObjectManager_, CameraManager& cameraManager_);

			// Save prefab
			void SavePrefab(size_t prefab);

			// Load prefab from file
			void LoadPrefab(size_t prefab, nlohmann::ordered_json& jsonFile);

			// Refresh prefab and reset data to its original values
			void RefreshPrefab(size_t prefab);

			// Delete prefab and file
			void DeletePrefab(size_t prefab);

			// Delete prefab file
			void DeletePrefabFile(std::string const& prefabName);

			// Saves the active objects in the Level into the json file
			void SaveLevel(std::string const& levelName);

			// Loads the active objects from the json file
			void LoadLevel(std::string const& levelName);

			// Loads all recorded Prefabs from their json file
			void LoadAllPrefabs();

			// Refresh all recorded Prefabs
			void ReloadAllPrefabs();

			// Deserialises the game object from json file
			GameObject JsonToGameObject(nlohmann::ordered_json const& jsonFile);

			// Serialises the game object given and its active components to json file format
			void GameObjectToJson(GameObject obj, nlohmann::ordered_json& jsonFile);

		private:
			// File path to the Levels folder
			std::string const levelFilePath{ "Assets/Levels/" };

			// File path to the Prefabs folder
			std::string const prefabFilePath{ "Assets/Prefabs/" };

			// File format to be used for serialisation
			std::string const fileFormat{ ".json" };

			// reference to game object manager
			GameObjectManager& manager;

			// reference to the camera manager
			CameraManager& cameraManager;
	};
}

#endif// __SERIALISE_MANAGER__