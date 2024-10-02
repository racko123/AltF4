/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       serialise_manager.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function definitions for the serialise manager class.
\log        29/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "serialise_manager.hpp"

//===================//
//  DEFINITIONS
//===================//
namespace Engine
{
	SerialiseManager::SerialiseManager(GameObjectManager& gameObjectManager)
		: manager(gameObjectManager)
	{

	}

	void SerialiseManager::SaveLevel(std::string const& levelName)
	{
		nlohmann::ordered_json jsonArray;

		std::string fileName = levelFilePath + levelName + fileFormat;

		std::ofstream file(fileName);

		if (!file.is_open())
		{
			THROW_ERROR("Unable to open Output File");
		}

		std::vector<Engine::GameObject> objects = manager.GetAllActiveGameObjects();

		for (size_t i{}; i < objects.size(); i++)
		{
			nlohmann::ordered_json jsonFile;
			GameObjectToJson(objects[i], jsonFile);
			jsonArray["GameObjects"].push_back(jsonFile);
		}

		file << jsonArray.dump(4);
		file.close();
	}

	void SerialiseManager::LoadLevel(std::string const& levelName)
	{
		std::string fileName = levelFilePath + levelName + fileFormat;
		std::ifstream file(fileName);

		if (!file.is_open())
		{
			THROW_ERROR("Unable to open Intput File");
		}

		nlohmann::ordered_json jsonArray;
		file >> jsonArray;
		file.close();

		if (jsonArray.contains("GameObjects"))
		{
			for (nlohmann::ordered_json const& jsonFile : jsonArray["GameObjects"])
			{
				std::string gameObjectName = jsonFile["Name"];

				// if game object name is referencing a prefab, create an instance instead
				GameObject gameObject;
				if (manager.IsPrefabRegistered(gameObjectName))
				{
					gameObject = manager.CreateInstanceByName(gameObjectName);
				}
				else
				{
					gameObject = manager.CreateGameObject();
				}

				if (jsonFile.contains("PhysicsComponent"))
				{
					if (manager.IsComponentActive<PhysicsComponent>(gameObject) == false)
					{
						manager.AddComponent<PhysicsComponent>(gameObject);
					}
					ComponentSerialiser::Deserialise(manager.GetComponent<PhysicsComponent>(gameObject), jsonFile["PhysicsComponent"]);
				}

				if (jsonFile.contains("TransformComponent"))
				{
					if (manager.IsComponentActive<TransformComponent>(gameObject) == false)
					{
						manager.AddComponent<TransformComponent>(gameObject);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<TransformComponent>(gameObject), jsonFile["TransformComponent"]);
				}

				if (jsonFile.contains("TextureComponent"))
				{
					if (manager.IsComponentActive<TextureComponent>(gameObject) == false)
					{
						manager.AddComponent<TextureComponent>(gameObject);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<TextureComponent>(gameObject), jsonFile["TextureComponent"]);
				}

				if (jsonFile.contains("CollisionComponent"))
				{
					if (manager.IsComponentActive<CollisionComponent>(gameObject) == false)
					{
						manager.AddComponent<CollisionComponent>(gameObject);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<CollisionComponent>(gameObject), jsonFile["CollisionComponent"]);
				}

				if (jsonFile.contains("ColorComponent"))
				{
					if (manager.IsComponentActive<ColorComponent>(gameObject) == false)
					{
						manager.AddComponent<ColorComponent>(gameObject);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<ColorComponent>(gameObject), jsonFile["ColorComponent"]);
				}

				if (jsonFile.contains("PlayerComponent"))
				{
					if (manager.IsComponentActive<PlayerComponent>(gameObject) == false)
					{
						manager.AddComponent<PlayerComponent>(gameObject);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<PlayerComponent>(gameObject), jsonFile["PlayerComponent"]);
				}
			}
		}
	}

	void SerialiseManager::LoadAllPrefabs()
	{
		for (const auto& entry : std::filesystem::directory_iterator(prefabFilePath))
		{
			if (entry.path().extension() == ".json")
			{
				std::ifstream file(entry.path());

				if (!file.is_open())
				{
					THROW_ERROR("Unable to open Intput File");
				}

				nlohmann::ordered_json jsonFile;
				file >> jsonFile;
				file.close();

				std::string gameObjectName = jsonFile["Name"];

				GameObject prefab = manager.CreateGameObject();

				if (jsonFile.contains("PhysicsComponent"))
				{
					if (manager.IsComponentActive<PhysicsComponent>(prefab) == false)
					{
						manager.AddComponent<PhysicsComponent>(prefab);
					}
					ComponentSerialiser::Deserialise(manager.GetComponent<PhysicsComponent>(prefab), jsonFile["PhysicsComponent"]);
				}

				if (jsonFile.contains("TransformComponent"))
				{
					if (manager.IsComponentActive<TransformComponent>(prefab) == false)
					{
						manager.AddComponent<TransformComponent>(prefab);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<TransformComponent>(prefab), jsonFile["TransformComponent"]);
				}

				// Kept just to see if the object is rendered at correct position
				if (jsonFile.contains("TextureComponent"))
				{
					if (manager.IsComponentActive<TextureComponent>(prefab) == false)
					{
						manager.AddComponent<TextureComponent>(prefab);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<TextureComponent>(prefab), jsonFile["TextureComponent"]);
				}

				if (jsonFile.contains("CollisionComponent"))
				{
					if (manager.IsComponentActive<CollisionComponent>(prefab) == false)
					{
						manager.AddComponent<CollisionComponent>(prefab);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<CollisionComponent>(prefab), jsonFile["CollisionComponent"]);
				}

				if (jsonFile.contains("ColorComponent"))
				{
					if (manager.IsComponentActive<ColorComponent>(prefab) == false)
					{
						manager.AddComponent<ColorComponent>(prefab);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<ColorComponent>(prefab), jsonFile["ColorComponent"]);
				}

				if (jsonFile.contains("PlayerComponent"))
				{
					if (manager.IsComponentActive<PlayerComponent>(prefab) == false)
					{
						manager.AddComponent<PlayerComponent>(prefab);
					}

					ComponentSerialiser::Deserialise(manager.GetComponent<PlayerComponent>(prefab), jsonFile["PlayerComponent"]);
				}

				manager.RegisterPrefab(gameObjectName, prefab);
			}
		}
	}

	void SerialiseManager::GameObjectToJson(GameObject obj, nlohmann::ordered_json& jsonFile)
	{
		jsonFile["Name"] = manager.GetObjectName(obj);

		if (manager.IsComponentActive<PhysicsComponent>(obj))
		{
			ComponentSerialiser::Serialise(manager.GetComponent<PhysicsComponent>(obj), jsonFile["PhysicsComponent"]);
		}

		if (manager.IsComponentActive<TransformComponent>(obj))
		{
			ComponentSerialiser::Serialise(manager.GetComponent<TransformComponent>(obj), jsonFile["TransformComponent"]);
		}

		if (manager.IsComponentActive<TextureComponent>(obj))
		{
			ComponentSerialiser::Serialise(manager.GetComponent<TextureComponent>(obj), jsonFile["TextureComponent"]);
		}

		if (manager.IsComponentActive<CollisionComponent>(obj))
		{
			ComponentSerialiser::Serialise(manager.GetComponent<CollisionComponent>(obj), jsonFile["CollisionComponent"]);
		}

		if (manager.IsComponentActive<ColorComponent>(obj))
		{
			ComponentSerialiser::Serialise(manager.GetComponent<ColorComponent>(obj), jsonFile["ColorComponent"]);
		}

		if (manager.IsComponentActive<PlayerComponent>(obj))
		{
			ComponentSerialiser::Serialise(manager.GetComponent<PlayerComponent>(obj), jsonFile["PlayerComponent"]);
		}
	}

}