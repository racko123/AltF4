/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       input_system.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function definitions for the input system class.
\log        23/09/24 - Created file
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

				//if (jsonFile.contains("PhysicsComponent"))
				//{
				//	if (manager.IsComponentActive<PhysicsComponent>(gameObject) == false)
				//	{
				//		manager.AddComponent<PhysicsComponent>(gameObject);
				//	}
				//
				//	PhysicsComponent& physics = manager.GetComponent<PhysicsComponent>(gameObject);
				//
				//	physics.frictionFactor = jsonFile["PhysicsComponent"]["FrictionFactor"];
				//	physics.isUsingExternalForces = jsonFile["PhysicsComponent"]["IsUsingExternalForces"];
				//	physics.mass_ = jsonFile["PhysicsComponent"]["Mass"];
				//	physics.velocity.x = jsonFile["PhysicsComponent"]["Velocity"][0];
				//	physics.velocity.y = jsonFile["PhysicsComponent"]["Velocity"][1];
				//}

				if (jsonFile.contains("TransformComponent"))
				{
					if (manager.IsComponentActive<TransformComponent>(gameObject) == false)
					{
						manager.AddComponent<TransformComponent>(gameObject);
					}

					Deserialise(manager.GetComponent<TransformComponent>(gameObject), jsonFile["TransformComponent"]);
				}

				//if (jsonFile.contains("TextureComponent"))
				//{
				//	// Texture no Set class?
				//}
				//
				//if (jsonFile.contains("CollisionComponent"))
				//{
				//	// Place Collision here if any
				//}
				//
				//if (jsonFile.contains("ColorComponent"))
				//{
				//	// Color No set ref
				//}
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

				//if (jsonFile.contains("PhysicsComponent"))
				//{
				//	if (manager.IsComponentActive<PhysicsComponent>(prefab) == false)
				//	{
				//		manager.AddComponent<PhysicsComponent>(prefab);
				//	}
				//
				//	PhysicsComponent& physics = manager.GetComponent<PhysicsComponent>(prefab);
				//
				//	physics.frictionFactor = jsonFile["PhysicsComponent"]["FrictionFactor"];
				//	physics.isUsingExternalForces = jsonFile["PhysicsComponent"]["IsUsingExternalForces"];
				//	physics.mass_ = jsonFile["PhysicsComponent"]["Mass"];
				//	physics.velocity.x = jsonFile["PhysicsComponent"]["Velocity"][0];
				//	physics.velocity.y = jsonFile["PhysicsComponent"]["Velocity"][1];
				//}

				if (jsonFile.contains("TransformComponent"))
				{
					if (manager.IsComponentActive<TransformComponent>(prefab) == false)
					{
						manager.AddComponent<TransformComponent>(prefab);
					}
	
					Deserialise(manager.GetComponent<TransformComponent>(prefab), jsonFile["TransformComponent"]);
				}

				// Kept just to see if the object is rendered at correct position
				if (jsonFile.contains("TextureComponent"))
				{
					if (manager.IsComponentActive<TextureComponent>(prefab) == false)
					{
						manager.AddComponent<TextureComponent>(prefab);
					}

					TextureComponent& texture = manager.GetComponent<TextureComponent>(prefab);

					texture.modelRef_ = jsonFile["TextureComponent"]["ModelReference"];
					texture.shaderRef_ = jsonFile["TextureComponent"]["ShaderReference"];
				}

				//if (jsonFile.contains("CollisionComponent"))
				//{
				//	// Place Collision here if any
				//}
				//
				//if (jsonFile.contains("ColorComponent"))
				//{
				//	// Color No set ref
				//}

				manager.RegisterPrefab(gameObjectName, prefab);
			}
		}
	}

	void SerialiseManager::GameObjectToJson(GameObject obj, nlohmann::ordered_json& jsonFile)
	{
		jsonFile["Name"] = manager.GetObjectName(obj);

		//if (manager.IsComponentActive<PhysicsComponent>(obj))
		//{
		//	PhysicsComponent& physics = manager.GetComponent<PhysicsComponent>(obj);
		//	jsonFile["PhysicsComponent"]["FrictionFactor"] = physics.frictionFactor;
		//	jsonFile["PhysicsComponent"]["IsUsingExternalForces"] = physics.isUsingExternalForces;
		//	jsonFile["PhysicsComponent"]["Mass"] = physics.mass_;
		//	jsonFile["PhysicsComponent"]["Velocity"] = { physics.velocity.x, physics.velocity.y };
		//}

		if (manager.IsComponentActive<TransformComponent>(obj))
		{
			Serialise(manager.GetComponent<TransformComponent>(obj), jsonFile["TransformComponent"]);
		}

		//if (manager.IsComponentActive<TextureComponent>(obj))
		//{
		//	TextureComponent& texture = manager.GetComponent<TextureComponent>(obj);
		//	jsonFile["TextureComponent"]["ModelReference"] = texture.GetModelRef();
		//	jsonFile["TextureComponent"]["ShaderReference"] = texture.GetShaderRef();
		//}
		//
		//if (manager.IsComponentActive<CollisionComponent>(obj))
		//{
		//	CollisionComponent& collision = manager.GetComponent<CollisionComponent>(obj);
		//}
		//
		//if (manager.IsComponentActive<ColorComponent>(obj))
		//{
		//	ColorComponent& color = manager.GetComponent<ColorComponent>(obj);
		//	jsonFile["ColorComponent"]["ModelReference"] = color.GetModelRef();
		//	jsonFile["ColorComponent"]["ShaderReference"] = color.GetShaderRef();
		//	jsonFile["ColorComponent"]["RGBAColor"] = { color.GetColor().r,color.GetColor().g,
		//												color.GetColor().b,color.GetColor().a };
		//}
	}








	void SerialiseManager::Serialise(TransformComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		jsonFile["FollowParent"] = component.followParent;
		jsonFile["LocalPosition"] = { component.localPosition.x, component.localPosition.y };
		jsonFile["Parent"] = component.parent;
		jsonFile["Position"] = { component.position.x, component.position.y };
		jsonFile["Rotation"] = component.rotation;
		jsonFile["Scale"] = { component.scale.x, component.scale.y };
		jsonFile["Tag"] = component.tag;
	}

	void SerialiseManager::Deserialise(TransformComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// Use GetData for safer derefencing, uses default values if key is missing
		component.followParent = GetData<bool>(jsonFile, "FollowParent", component.followParent);
		component.localPosition.x = GetArrayData<float>(jsonFile, "LocalPosition", 0, component.localPosition.x);
		component.localPosition.y = GetArrayData<float>(jsonFile, "LocalPosition", 1, component.localPosition.y);
		component.parent = GetData<size_t>(jsonFile, "Parent", component.parent);
		component.position.x = GetArrayData<float>(jsonFile, "Position", 0, component.position.x);
		component.position.y = GetArrayData<float>(jsonFile, "Position", 1, component.position.y);
		component.rotation = GetData<float>(jsonFile, "Rotation", component.rotation);
		component.scale.x = GetArrayData<float>(jsonFile, "Scale", 0, component.scale.x);
		component.scale.y = GetArrayData<float>(jsonFile, "Scale", 1, component.scale.y);
		component.tag = GetData<size_t>(jsonFile, "Tag", component.tag);
	}
}
