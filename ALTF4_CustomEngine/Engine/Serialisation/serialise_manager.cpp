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
	SerialiseManager::SerialiseManager(GameObjectManager& gameObjectManager, AssetManager& assetManager)
		: gameObjectManager_(gameObjectManager), assetManager_(assetManager)
	{

	}

	void SerialiseManager::SavePrefab(std::string const& prefabName)
	{
		if (assetManager_.IsPrefabRegistered(prefabName) == false)
		{
			THROW_ERROR("Attempted to save a prefab that is not registered: " + prefabName);
		}

		nlohmann::ordered_json jsonFile;
		Prefab const& prefabObject = assetManager_.GetPrefab(prefabName);

		jsonFile["Name"] = prefabName;

		for (std::string const& componentName : prefabObject.activeComponents)
		{
			if (componentName == "PhysicsComponent")
			{
				ComponentSerialiser::Serialise(prefabObject.physicsComponent, jsonFile["PhysicsComponent"]);
			}
			else if (componentName == "TransformComponent")
			{
				ComponentSerialiser::Serialise(prefabObject.transformComponent, jsonFile["TransformComponent"]);
			}
			else if (componentName == "TextureComponent")
			{
				ComponentSerialiser::Serialise(prefabObject.textureComponent, jsonFile["TextureComponent"]);
			}
			else if (componentName == "CollisionComponent")
			{
				ComponentSerialiser::Serialise(prefabObject.collisionComponent, jsonFile["CollisionComponent"]);
			}
			else if (componentName == "ColorComponent")
			{
				ComponentSerialiser::Serialise(prefabObject.colorComponent, jsonFile["ColorComponent"]);
			}
			else if (componentName == "LogicComponent")
			{
				ComponentSerialiser::Serialise(prefabObject.logicComponent, jsonFile["LogicComponent"]);
			}
		}

		std::string fileName = prefabFilePath + prefabName + fileFormat;
		std::ofstream file(fileName);

		if (!file.is_open())
		{
			THROW_ERROR("Unable to open Output File");
		}

		file << jsonFile.dump(4);
		file.close();
	}

	void SerialiseManager::LoadPrefab(nlohmann::ordered_json& jsonFile)
	{
		if (jsonFile.contains("Name") == false)
		{
			Window::Console::Log("Failed to load prefab: " + jsonFile);
			return;
		}

		std::string prefabName = jsonFile["Name"];
		
		Prefab prefabObject{};

		if (assetManager_.IsPrefabRegistered(prefabName) == true)
		{
			// note that this makes a copy
			prefabObject = assetManager_.GetPrefab(prefabName);
		}

		if (jsonFile.contains("PhysicsComponent"))
		{
			prefabObject.activeComponents.push_back("PhysicsComponent");
			ComponentSerialiser::Deserialise(prefabObject.physicsComponent, jsonFile["PhysicsComponent"]);
		}

		if (jsonFile.contains("TransformComponent"))
		{
			prefabObject.activeComponents.push_back("TransformComponent");
			ComponentSerialiser::Deserialise(prefabObject.transformComponent, jsonFile["TransformComponent"]);
		}

		if (jsonFile.contains("TextureComponent"))
		{
			prefabObject.activeComponents.push_back("TextureComponent");
			ComponentSerialiser::Deserialise(prefabObject.textureComponent, jsonFile["TextureComponent"]);
		}

		if (jsonFile.contains("CollisionComponent"))
		{
			prefabObject.activeComponents.push_back("CollisionComponent");
			ComponentSerialiser::Deserialise(prefabObject.collisionComponent, jsonFile["CollisionComponent"]);
		}

		if (jsonFile.contains("ColorComponent"))
		{
			prefabObject.activeComponents.push_back("ColorComponent");
			ComponentSerialiser::Deserialise(prefabObject.colorComponent, jsonFile["ColorComponent"]);
		}

		if (jsonFile.contains("LogicComponent"))
		{
			prefabObject.activeComponents.push_back("LogicComponent");
			ComponentSerialiser::Deserialise(prefabObject.logicComponent, jsonFile["ColorComponent"]);
		}

		// remove duplicates
		std::sort(prefabObject.activeComponents.begin(), prefabObject.activeComponents.end());
		auto last = std::unique(prefabObject.activeComponents.begin(), prefabObject.activeComponents.end());
		prefabObject.activeComponents.erase(last, prefabObject.activeComponents.end());

		// this will override if the prefab already exist in the map
		assetManager_.RegisterPrefab(prefabName, prefabObject);
	}

	void SerialiseManager::RefreshPrefab(std::string const& prefabName)
	{
		std::string fileName = prefabFilePath + prefabName + fileFormat;
		std::ifstream file(fileName);

		if (!file.is_open())
		{
			THROW_ERROR("Unable to open Input File");
		}

		nlohmann::ordered_json jsonArray;
		file >> jsonArray;
		file.close();
		
		LoadPrefab(jsonArray);
	}

	void SerialiseManager::DeletePrefabFile(std::string const& prefabName)
	{
		std::string fileName = prefabFilePath + prefabName + fileFormat;

		if (std::filesystem::exists(fileName))
		{
			if (std::filesystem::remove(fileName))
			{
				Window::Console::Log("Deleted prefab: " + prefabName);
			}
			else
			{
				Window::Console::Log("Failed to delete prefab: " + prefabName);
			}
		}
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

		std::vector<Engine::GameObject> objects = gameObjectManager_.GetAllActiveGameObjects();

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
				if (jsonFile.contains("Name") == false)
				{
					continue;
				}

				std::string gameObjectName = jsonFile["Name"];

				// if game object name is referencing a prefab, create an instance instead
				GameObject gameObject;

				if (jsonFile.contains("Prefab") == true)
				{
					std::string prefabName = jsonFile["Prefab"];

					if (assetManager_.IsPrefabRegistered(prefabName))
					{
						gameObject = gameObjectManager_.CreatePrefabInstance(prefabName);
					}
					else
					{
						gameObject = gameObjectManager_.CreateGameObject();
					}
				}
				else
				{
					gameObject = gameObjectManager_.CreateGameObject();
				}

				gameObjectManager_.RenameObject(gameObject, gameObjectName);

				if (jsonFile.contains("PhysicsComponent"))
				{
					if (gameObjectManager_.IsComponentActive<PhysicsComponent>(gameObject) == false)
					{
						gameObjectManager_.AddComponent<PhysicsComponent>(gameObject);
					}
					ComponentSerialiser::Deserialise(gameObjectManager_.GetComponent<PhysicsComponent>(gameObject), jsonFile["PhysicsComponent"]);
				}
				
				if (jsonFile.contains("TransformComponent"))
				{
					if (gameObjectManager_.IsComponentActive<TransformComponent>(gameObject) == false)
					{
						gameObjectManager_.AddComponent<TransformComponent>(gameObject);
					}
				
					ComponentSerialiser::Deserialise(gameObjectManager_.GetComponent<TransformComponent>(gameObject), jsonFile["TransformComponent"]);
				}
				
				if (jsonFile.contains("TextureComponent"))
				{
					if (gameObjectManager_.IsComponentActive<TextureComponent>(gameObject) == false)
					{
						gameObjectManager_.AddComponent<TextureComponent>(gameObject);
					}
				
					ComponentSerialiser::Deserialise(gameObjectManager_.GetComponent<TextureComponent>(gameObject), jsonFile["TextureComponent"]);
				}
				
				if (jsonFile.contains("CollisionComponent"))
				{
					if (gameObjectManager_.IsComponentActive<CollisionComponent>(gameObject) == false)
					{
						gameObjectManager_.AddComponent<CollisionComponent>(gameObject);
					}
				
					ComponentSerialiser::Deserialise(gameObjectManager_.GetComponent<CollisionComponent>(gameObject), jsonFile["CollisionComponent"]);
				}
				
				if (jsonFile.contains("ColorComponent"))
				{
					if (gameObjectManager_.IsComponentActive<ColorComponent>(gameObject) == false)
					{
						gameObjectManager_.AddComponent<ColorComponent>(gameObject);
					}
				
					ComponentSerialiser::Deserialise(gameObjectManager_.GetComponent<ColorComponent>(gameObject), jsonFile["ColorComponent"]);
				}
				
				if (jsonFile.contains("LogicComponent"))
				{
					if (gameObjectManager_.IsComponentActive<LogicComponent>(gameObject) == false)
					{
						gameObjectManager_.AddComponent<LogicComponent>(gameObject);
					}
				
					ComponentSerialiser::Deserialise(gameObjectManager_.GetComponent<LogicComponent>(gameObject), jsonFile["LogicComponent"]);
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

				LoadPrefab(jsonFile);
			}
		}
	}

	void SerialiseManager::RefreshAllPrefabs()
	{
		LoadAllPrefabs();
		// for (const auto& entry : std::filesystem::directory_iterator(prefabFilePath))
		// {
		// 	if (entry.path().extension() == ".json")
		// 	{
		// 		std::ifstream file(entry.path());
		// 
		// 		if (!file.is_open())
		// 		{
		// 			THROW_ERROR("Unable to open Intput File");
		// 		}
		// 
		// 		nlohmann::ordered_json jsonFile;
		// 		file >> jsonFile;
		// 		file.close();
		// 		LoadPrefab(jsonFile);
		// 	}
		// }
	}

	void SerialiseManager::GameObjectToJson(GameObject obj, nlohmann::ordered_json& jsonFile)
	{
		GameObjectData const& data = gameObjectManager_.GetGameObjectData(obj);

		jsonFile["Name"] = data.name;

		if (data.isInstancedFromPrefab == true)
		{
			jsonFile["Prefab"] = data.prefabReference;
		}

		if (gameObjectManager_.IsComponentActive<PhysicsComponent>(obj))
		{
			ComponentSerialiser::Serialise(gameObjectManager_.GetComponent<PhysicsComponent>(obj), jsonFile["PhysicsComponent"]);
		}

		if (gameObjectManager_.IsComponentActive<TransformComponent>(obj))
		{
			ComponentSerialiser::Serialise(gameObjectManager_.GetComponent<TransformComponent>(obj), jsonFile["TransformComponent"]);
		}

		if (gameObjectManager_.IsComponentActive<TextureComponent>(obj))
		{
			ComponentSerialiser::Serialise(gameObjectManager_.GetComponent<TextureComponent>(obj), jsonFile["TextureComponent"]);
		}

		if (gameObjectManager_.IsComponentActive<CollisionComponent>(obj))
		{
			ComponentSerialiser::Serialise(gameObjectManager_.GetComponent<CollisionComponent>(obj), jsonFile["CollisionComponent"]);
		}

		if (gameObjectManager_.IsComponentActive<ColorComponent>(obj))
		{
			ComponentSerialiser::Serialise(gameObjectManager_.GetComponent<ColorComponent>(obj), jsonFile["ColorComponent"]);
		}

		if (gameObjectManager_.IsComponentActive<LogicComponent>(obj))
		{
			ComponentSerialiser::Serialise(gameObjectManager_.GetComponent<LogicComponent>(obj), jsonFile["LogicComponent"]);
		}
	}

}