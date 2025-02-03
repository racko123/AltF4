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
	SerialiseManager::SerialiseManager(GameObjectManager& gameObjectManager_, CameraManager& cameraManager_)
		: manager(gameObjectManager_), cameraManager(cameraManager_)
	{

	}

	void SerialiseManager::SavePrefab(size_t prefab)
	{
		nlohmann::ordered_json jsonFile;
		GameObjectToJson(prefab, jsonFile);
		std::string objectName = manager.GetObjectName(prefab);
		std::string fileName = prefabFilePath + objectName + fileFormat;
		std::ofstream file(fileName);
		if (!file.is_open())
		{
			THROW_ERROR("Unable to open Output File");
		}
		file << jsonFile.dump(4);
		file.close();
		Window::Console::Log("Saved Prefab: " + objectName);
	}

	void SerialiseManager::LoadPrefab(size_t prefab, nlohmann::ordered_json& jsonFile)
	{
		std::string prefabName = jsonFile["Name"];

		Window::Console::Log("Load Prefab: " + prefabName);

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

		if (jsonFile.contains("ParticleComponent"))
		{
			if (manager.IsComponentActive<ParticleComponent>(prefab) == false)
			{
				manager.AddComponent<ParticleComponent>(prefab);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<ParticleComponent>(prefab), jsonFile["ParticleComponent"]);
		}

		if (jsonFile.contains("LightComponent"))
		{
			if (manager.IsComponentActive<LightComponent>(prefab) == false)
			{
				manager.AddComponent<LightComponent>(prefab);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<LightComponent>(prefab), jsonFile["LightComponent"]);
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

		if (jsonFile.contains("LogicComponent"))
		{
			if (manager.IsComponentActive<LogicComponent>(prefab) == false)
			{
				manager.AddComponent<LogicComponent>(prefab);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<LogicComponent>(prefab), jsonFile["LogicComponent"]);
		}

		if (jsonFile.contains("DataComponent"))
		{
			if (manager.IsComponentActive<DataComponent>(prefab) == false)
			{
				manager.AddComponent<DataComponent>(prefab);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<DataComponent>(prefab), jsonFile["DataComponent"]);
		}

		if (jsonFile.contains("CameraComponent"))
		{
			if (manager.IsComponentActive<CameraComponent>(prefab) == false)
			{
				manager.AddComponent<CameraComponent>(prefab);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<CameraComponent>(prefab), jsonFile["CameraComponent"]);
			manager.GetComponent<CameraComponent>(prefab).cameraIndex = prefab;
		}

		if (jsonFile.contains("AudioComponent"))
		{
			if (manager.IsComponentActive<AudioComponent>(prefab) == false)
			{
				manager.AddComponent<AudioComponent>(prefab);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<AudioComponent>(prefab), jsonFile["AudioComponent"]);
		}

		if (jsonFile.contains("ForcesComponent"))
		{
			if (manager.IsComponentActive<ForcesComponent>(prefab) == false)
			{
				manager.AddComponent<ForcesComponent>(prefab);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<ForcesComponent>(prefab), jsonFile["ForcesComponent"]);
		}

		if (jsonFile.contains("AnimationComponent"))
		{
			if (manager.IsComponentActive<AnimationComponent>(prefab) == false)
			{
				manager.AddComponent<AnimationComponent>(prefab);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<AnimationComponent>(prefab), jsonFile["AnimationComponent"]);
		}

		if (jsonFile.contains("TimerComponent"))
		{
			if (manager.IsComponentActive<TimerComponent>(prefab) == false)
			{
				manager.AddComponent<TimerComponent>(prefab);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<TimerComponent>(prefab), jsonFile["TimerComponent"]);
		}

		if (jsonFile.contains("TextComponent"))
		{
			if (manager.IsComponentActive<TextComponent>(prefab) == false)
			{
				manager.AddComponent<TextComponent>(prefab);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<TextComponent>(prefab), jsonFile["TextComponent"]);
		}

		if (jsonFile.contains("AIComponent"))
		{
			if (manager.IsComponentActive<AIComponent>(prefab) == false)
			{
				manager.AddComponent<AIComponent>(prefab);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<AIComponent>(prefab), jsonFile["AIComponent"]);
		}

		if (manager.IsPrefabRegistered(prefabName) == false)
		{
			manager.RegisterPrefab(prefabName, prefab);
		}
	}

	void SerialiseManager::RefreshPrefab(size_t prefab)
	{
		std::string prefabName = manager.GetObjectName(prefab);
		std::string fileName = prefabFilePath + prefabName + fileFormat;
		std::ifstream file(fileName);

		if (!file.is_open())
		{
			THROW_ERROR("Unable to open Input File: " + fileName);
		}

		nlohmann::ordered_json jsonArray;
		file >> jsonArray;
		file.close();
		
		LoadPrefab(prefab, jsonArray);
	}

	void SerialiseManager::DeletePrefab(size_t prefab)
	{
		std::string prefabName = manager.GetObjectName(prefab);
		DeletePrefabFile(prefabName);
	}

	void SerialiseManager::DeletePrefabFile(std::string const& prefabName)
	{
		std::string fileName = prefabFilePath + prefabName + fileFormat;

		if (std::filesystem::exists(fileName))
		{
			if (std::filesystem::remove(fileName))
			{
				Window::Console::Log("Deleted Prefab: " + prefabName);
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

		jsonArray["MainCamera"] = static_cast<int>(cameraManager.mainCameraIndex);

		for (auto const& [layerName, layer] : manager.GetLayers())
		{	
			//jsonArray["Layers"][layerName]["Priority"] = layer.priority;
			for (size_t id : layer.GetAllGameObjects()) 
			{
				jsonArray["Layers"][layerName]["ID"].push_back(id);
			}
		}

		std::ofstream file(fileName);

		if (!file.is_open())
		{
			THROW_ERROR("Unable to open Output File");
		}

		std::vector<Engine::GameObject> objects = manager.GetAllActiveGameObjects();

		for (size_t i{}; i < objects.size(); i++)
		{
			nlohmann::ordered_json jsonFile;
			jsonFile["ID"] = objects[i];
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
			Window::Console::Log("Unable to open Input File: " + levelName);
			return;
			// THROW_ERROR("Unable to open Input File");
		}

		nlohmann::ordered_json jsonArray;
		file >> jsonArray;
		file.close();

		std::unordered_map<size_t, size_t> idPairs;
		if (jsonArray.contains("GameObjects"))
		{
			for (nlohmann::ordered_json const& jsonFile : jsonArray["GameObjects"])
			{
				GameObject gameObject = JsonToGameObject(jsonFile);

				if (gameObject == SIZE_MAX) continue;

				// Compare old ids with new ids to resolve id discrepency for layers
				if (jsonFile.contains("ID") == false)
				{
					// default, new id is the same as old id since no id are set
					idPairs[gameObject] = gameObject;
				}
				else
				{
					// new implementation, with layers, all objects should be serialised with 
					// unique IDs so there shouldnt be conflicting oldID
					int oldID = jsonFile["ID"].get<int>();
					idPairs[oldID] = gameObject;
				}
			}
		}

		if (jsonArray.contains("MainCamera"))
		{
			int oldCameraID = jsonArray["MainCamera"].get<int>();
			cameraManager.mainCameraIndex = idPairs[oldCameraID];
		}

		if (jsonArray.contains("Layers"))
		{
			for (auto const& [layerName, layerData] : jsonArray["Layers"].items())
			{
				manager.AddLayer(layerName);

				//int priority = jsonArray["Layers"][layerName]["Priority"].get<int>();
				//manager.SetLayerPriority(layerName, priority);

				for (auto const& id : layerData["ID"])
				{
					if (id.is_number_integer())
					{
						int oldID = id.get<int>();
						manager.AddGameObjectToLayer(idPairs[oldID], layerName);
					}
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
					THROW_ERROR("Unable to open Input File");
				}

				nlohmann::ordered_json jsonFile;
				file >> jsonFile;
				file.close();

				GameObject prefab = manager.CreateGameObject();
				LoadPrefab(prefab, jsonFile);
			}
		}
	}

	void SerialiseManager::ReloadAllPrefabs()
	{
		manager.ResetPrefabs();
		LoadAllPrefabs();
		//for (const auto& entry : std::filesystem::directory_iterator(prefabFilePath))
		//{
		//	if (entry.path().extension() == ".json")
		//	{
		//		std::ifstream file(entry.path());
		//
		//		if (!file.is_open())
		//		{
		//			THROW_ERROR("Unable to open Input File");
		//		}
		//
		//		nlohmann::ordered_json jsonFile;
		//		file >> jsonFile;
		//		file.close();
		//
		//		bool prefabExist = false;
		//		for (auto& prefab : manager.GetPrefabList())
		//		{
		//			if (prefab.first == jsonFile["name"])
		//			{	
		//				LoadPrefab(prefab.second, jsonFile);
		//				prefabExist = true;
		//				break;
		//			}
		//		}
		//	}
		//}
	}

	GameObject SerialiseManager::JsonToGameObject(nlohmann::ordered_json const& jsonFile)
	{
		if (jsonFile.contains("Name") == false)
		{
			return SIZE_MAX;
		}

		std::string gameObjectName = jsonFile["Name"];

		// if game object name is referencing a prefab, create an instance instead
		GameObject gameObject;
		bool isPrefab = jsonFile.contains("Prefab");
		if (isPrefab == true)
		{
			std::string prefabName = jsonFile["Prefab"];

			if (manager.IsPrefabRegistered(prefabName))
			{
				gameObject = manager.CreatePrefabInstance(prefabName);
			}
			else
			{
				gameObject = manager.CreateGameObject();
			}
		}
		else
		{
			gameObject = manager.CreateGameObject();
		}

		manager.RenameObject(gameObject, gameObjectName);

		if (jsonFile.contains("PhysicsComponent"))
		{
			if (manager.IsComponentActive<PhysicsComponent>(gameObject) == false)
			{
				manager.AddComponent<PhysicsComponent>(gameObject);
			}
			ComponentSerialiser::Deserialise(manager.GetComponent<PhysicsComponent>(gameObject), jsonFile["PhysicsComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockPhysics = false;
		}

		if (jsonFile.contains("TransformComponent"))
		{
			if (manager.IsComponentActive<TransformComponent>(gameObject) == false)
			{
				manager.AddComponent<TransformComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<TransformComponent>(gameObject), jsonFile["TransformComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockTransform = false;
		}

		if (jsonFile.contains("TextureComponent"))
		{
			if (manager.IsComponentActive<TextureComponent>(gameObject) == false)
			{
				manager.AddComponent<TextureComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<TextureComponent>(gameObject), jsonFile["TextureComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockTexture = false;
		}

		if (jsonFile.contains("CollisionComponent"))
		{
			if (manager.IsComponentActive<CollisionComponent>(gameObject) == false)
			{
				manager.AddComponent<CollisionComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<CollisionComponent>(gameObject), jsonFile["CollisionComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockCollision = false;
		}

		if (jsonFile.contains("ColorComponent"))
		{
			if (manager.IsComponentActive<ColorComponent>(gameObject) == false)
			{
				manager.AddComponent<ColorComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<ColorComponent>(gameObject), jsonFile["ColorComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockColor = false;
		}

		if (jsonFile.contains("ParticleComponent"))
		{
			if (manager.IsComponentActive<ParticleComponent>(gameObject) == false)
			{
				manager.AddComponent<ParticleComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<ParticleComponent>(gameObject), jsonFile["ParticleComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockParticle = false;
		}

		if (jsonFile.contains("LightComponent"))
		{
			if (manager.IsComponentActive<LightComponent>(gameObject) == false)
			{
				manager.AddComponent<LightComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<LightComponent>(gameObject), jsonFile["LightComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockLight = false;
		}

		if (jsonFile.contains("LogicComponent"))
		{
			if (manager.IsComponentActive<LogicComponent>(gameObject) == false)
			{
				manager.AddComponent<LogicComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<LogicComponent>(gameObject), jsonFile["LogicComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockLogic = false;
		}

		if (jsonFile.contains("DataComponent"))
		{
			if (manager.IsComponentActive<DataComponent>(gameObject) == false)
			{
				manager.AddComponent<DataComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<DataComponent>(gameObject), jsonFile["DataComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockData = false;
		}

		if (jsonFile.contains("CameraComponent"))
		{
			if (manager.IsComponentActive<CameraComponent>(gameObject) == false)
			{
				manager.AddComponent<CameraComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<CameraComponent>(gameObject), jsonFile["CameraComponent"]);
			manager.GetComponent<CameraComponent>(gameObject).cameraIndex = gameObject;
			if (isPrefab) manager.GetObjectData(gameObject).lockCamera = false;
		}

		if (jsonFile.contains("AudioComponent"))
		{
			if (manager.IsComponentActive<AudioComponent>(gameObject) == false)
			{
				manager.AddComponent<AudioComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<AudioComponent>(gameObject), jsonFile["AudioComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockAudio = false;
		}

		if (jsonFile.contains("ForcesComponent"))
		{
			if (manager.IsComponentActive<ForcesComponent>(gameObject) == false)
			{
				manager.AddComponent<ForcesComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<ForcesComponent>(gameObject), jsonFile["ForcesComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockForces = false;
		}

		if (jsonFile.contains("TimerComponent"))
		{
			if (manager.IsComponentActive<TimerComponent>(gameObject) == false)
			{
				manager.AddComponent<TimerComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<TimerComponent>(gameObject), jsonFile["TimerComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockTimer = false;
		}

		if (jsonFile.contains("AnimationComponent"))
		{
			if (manager.IsComponentActive<AnimationComponent>(gameObject) == false)
			{
				manager.AddComponent<AnimationComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<AnimationComponent>(gameObject), jsonFile["AnimationComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockAnimation = false;
		}

		if (jsonFile.contains("TextComponent"))
		{
			if (manager.IsComponentActive<TextComponent>(gameObject) == false)
			{
				manager.AddComponent<TextComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<TextComponent>(gameObject), jsonFile["TextComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockText = false;
		}

		if (jsonFile.contains("AIComponent"))
		{
			if (manager.IsComponentActive<AIComponent>(gameObject) == false)
			{
				manager.AddComponent<AIComponent>(gameObject);
			}

			ComponentSerialiser::Deserialise(manager.GetComponent<AIComponent>(gameObject), jsonFile["AIComponent"]);
			if (isPrefab) manager.GetObjectData(gameObject).lockAI = false;
		}

		return gameObject;
	}

	void SerialiseManager::GameObjectToJson(GameObject obj, nlohmann::ordered_json& jsonFile)
	{
		GameObjectData const& data = manager.GetObjectData(obj);
		jsonFile["Name"] = data.name;

		if (data.isPrefabInstance == true)
		{
			jsonFile["Prefab"] = data.prefabName;
		}

		if (manager.IsComponentActive<PhysicsComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockPhysics == false)
			ComponentSerialiser::Serialise(manager.GetComponent<PhysicsComponent>(obj), jsonFile["PhysicsComponent"]);
		}

		if (manager.IsComponentActive<TransformComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockTransform == false)
			ComponentSerialiser::Serialise(manager.GetComponent<TransformComponent>(obj), jsonFile["TransformComponent"]);
		}

		if (manager.IsComponentActive<TextureComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockTexture == false)
			ComponentSerialiser::Serialise(manager.GetComponent<TextureComponent>(obj), jsonFile["TextureComponent"]);
		}

		if (manager.IsComponentActive<CollisionComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockCollision == false)
			ComponentSerialiser::Serialise(manager.GetComponent<CollisionComponent>(obj), jsonFile["CollisionComponent"]);
		}

		if (manager.IsComponentActive<ColorComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockColor == false)
			ComponentSerialiser::Serialise(manager.GetComponent<ColorComponent>(obj), jsonFile["ColorComponent"]);
		}

		if (manager.IsComponentActive<ParticleComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockParticle == false)
				ComponentSerialiser::Serialise(manager.GetComponent<ParticleComponent>(obj), jsonFile["ParticleComponent"]);
		}

		if (manager.IsComponentActive<LightComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockLight == false)
				ComponentSerialiser::Serialise(manager.GetComponent<LightComponent>(obj), jsonFile["LightComponent"]);
		}

		if (manager.IsComponentActive<LogicComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockLogic == false)
			ComponentSerialiser::Serialise(manager.GetComponent<LogicComponent>(obj), jsonFile["LogicComponent"]);
		}

		if (manager.IsComponentActive<DataComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockData == false)
				ComponentSerialiser::Serialise(manager.GetComponent<DataComponent>(obj), jsonFile["DataComponent"]);
		}

		if (manager.IsComponentActive<CameraComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockCamera == false)
				ComponentSerialiser::Serialise(manager.GetComponent<CameraComponent>(obj), jsonFile["CameraComponent"]);
		}

		if (manager.IsComponentActive<AudioComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockAudio == false)
				ComponentSerialiser::Serialise(manager.GetComponent<AudioComponent>(obj), jsonFile["AudioComponent"]);
		}

		if (manager.IsComponentActive<ForcesComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockForces == false)
				ComponentSerialiser::Serialise(manager.GetComponent<ForcesComponent>(obj), jsonFile["ForcesComponent"]);
		}

		if (manager.IsComponentActive<TimerComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockTimer == false)
				ComponentSerialiser::Serialise(manager.GetComponent<TimerComponent>(obj), jsonFile["TimerComponent"]);
		}

		if (manager.IsComponentActive<AnimationComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockAnimation == false)
				ComponentSerialiser::Serialise(manager.GetComponent<AnimationComponent>(obj), jsonFile["AnimationComponent"]);
		}

		if (manager.IsComponentActive<TextComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockText == false)
				ComponentSerialiser::Serialise(manager.GetComponent<TextComponent>(obj), jsonFile["TextComponent"]);
		}

		if (manager.IsComponentActive<AIComponent>(obj))
		{
			if (data.isPrefabInstance == false || data.lockAI == false)
				ComponentSerialiser::Serialise(manager.GetComponent<AIComponent>(obj), jsonFile["AIComponent"]);
		}
	}
}