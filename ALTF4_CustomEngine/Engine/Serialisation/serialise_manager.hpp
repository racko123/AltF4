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
			SerialiseManager(GameObjectManager& gameObjectManager);

			void SaveLevel(std::string const& levelName);
			void LoadLevel(std::string const& levelName);

			void LoadAllPrefabs();

			void GameObjectToJson(GameObject obj, nlohmann::ordered_json& jsonFile);

		private:
			// general file paths
			std::string const levelFilePath{ "Assets/Levels/" };
			std::string const prefabFilePath{ "Assets/Prefabs/" };
			std::string const fileFormat{ ".json" };

			// reference to game object manager
			GameObjectManager& manager;
	};
}

#endif// __SERIALISE_MANAGER__