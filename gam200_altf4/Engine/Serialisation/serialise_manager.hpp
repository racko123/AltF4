/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		system_manager.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the SystemManager class, which is
			responsible for managing the lifecycle of systems within the engine.
\log		11/09/24 - Created file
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
#include "../Objects/game_object_manager.hpp"
#include"../Components/component_manager.hpp"

// Individual components for Prefab
#include "../Systems/Collision/collision_component.hpp"
#include "../Systems/Graphics/color_component.hpp"
#include "../Systems/Graphics/texture_component.hpp"
#include "../Systems/Physics/physics_component.hpp"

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

		protected:

			// You may consider shifting this functions to a helper class
			// 
			// TO BE IMPLEMENTED
			// For your sanity, please create helper functions lmao

			// Get data from the json file by key. If key is missing, default value is used.
			template<typename T>
			T GetData(nlohmann::json const& jsonFile, std::string const& key, T defaultValue)
			{
				return jsonFile.contains(key) ? jsonFile[key].get<T>() : defaultValue;
			}

			// Get data from the json file by key and array index. If key is missing or array index is out of range, 
			// default value is used.
			template<typename T>
			T GetArrayData(nlohmann::json const& jsonFile, std::string const& key, size_t index, T defaultValue)
			{
				if (jsonFile.contains(key) && jsonFile[key].is_array() && index < jsonFile[key].size()) 
				{
					return jsonFile[key][index].get<T>();
				}

				return defaultValue;
			}

			// Serialiser and Deserialiser for TransformComponent
			void Serialise(TransformComponent const& component, nlohmann::ordered_json& jsonFile);
			void Deserialise(TransformComponent& component, nlohmann::ordered_json const& jsonFile);

			// The rest to be completed
			void Serialise(PhysicsComponent const& component, nlohmann::ordered_json& jsonFile);
			void Deserialise(PhysicsComponent& component, nlohmann::ordered_json const& jsonFile);

			void Serialise(CollisionComponent const& component, nlohmann::ordered_json& jsonFile);
			void Deserialise(CollisionComponent& component, nlohmann::ordered_json const& jsonFile);

			void Serialise(ColorComponent const& component, nlohmann::ordered_json& jsonFile);
			void Deserialise(ColorComponent& component, nlohmann::ordered_json const& jsonFile);

			void Serialise(TextureComponent const& component, nlohmann::ordered_json& jsonFile);
			void Deserialise(TextureComponent& component, nlohmann::ordered_json const& jsonFile);

		private:
			// general file paths
			std::string const levelFilePath{ "Assets/Levels/" };
			std::string const prefabFilePath{ "Assets/Prefabs/" };
			std::string const fileFormat{ ".json" };

			// reference to game object manager
			GameObjectManager& manager;
	};
}

#endif __SERIALISE_MANAGER__