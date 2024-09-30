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
	void SerialiseManager::Serialise(GameObjectManager& manager)
	{
		PrefabData p;
		nlohmann::ordered_json jArray;
		std::string fileName = "Assets/Levels/text.json";
		std::ofstream file(fileName);

		if (!file.is_open()) 
		{
			THROW_ERROR("Unable to open Output File");
		}

		std::vector<Engine::GameObject> objects = manager.GetAllActiveGameObjects();

		for (size_t i{}; i < objects.size(); i++)
		{
			InitialisePrefab(p, manager, objects[i], jArray);
		}
		file << jArray.dump(4);
		file.close();
	}

	void SerialiseManager::Deserialise(GameObjectManager& manager, std::string const& path) {
		PrefabData p;
		std::ifstream file(path);
		if (!file.is_open()) 
		{
			THROW_ERROR("Unable to open Intput File");
		}

		nlohmann::ordered_json j;
		file >> j;
		file.close();

		if (j.contains("GameObjects")) 
		{
			for (const nlohmann::ordered_json& gameObject : j["GameObjects"])
			{
				/*manager.CreateGameObject();*/
				p.name = gameObject["Name"];

				if (gameObject.contains("PhysicsComponent"))
				{
					p.physics.frictionFactor_ = gameObject["PhysicsComponent"]["FrictionFactor"];
					p.physics.isUsingExternalForces_ = gameObject["PhysicsComponent"]["IsUsingExternalForces"];
					p.physics.mass_ = gameObject["PhysicsComponent"]["Mass"];
					p.physics.velocity_.x = gameObject["PhysicsComponent"]["Velocity"][0];
					p.physics.velocity_.y = gameObject["PhysicsComponent"]["Velocity"][1];
				}

				if (gameObject.contains("TransformComponent"))
				{
					p.transform.followParent_ = gameObject["TransformComponent"]["FollowParent"];
					p.transform.localPosition_.x = gameObject["TransformComponent"]["LocalPosition"][0];
					p.transform.localPosition_.y = gameObject["TransformComponent"]["LocalPosition"][1];
					p.transform.parent_ = gameObject["TransformComponent"]["Parent"];
					p.transform.position_.x = gameObject["TransformComponent"]["Position"][0];
					p.transform.position_.y = gameObject["TransformComponent"]["Position"][1];
					p.transform.rotation_ = gameObject["TransformComponent"]["Rotation"];
					p.transform.scale_.x = gameObject["TransformComponent"]["Scale"][0];
					p.transform.scale_.y = gameObject["TransformComponent"]["Scale"][1];
					p.transform.tag_ = gameObject["TransformComponent"]["Tag"];
				}

				if (gameObject.contains("TextureComponent"))
				{
					// Texture no Set class?
				}

				if (gameObject.contains("CollisionComponent"))
				{
					// Place Collision here if any
				}

				if (gameObject.contains("ColorComponent"))
				{
					//// Color No set ref
					p.color.SetColor(gameObject["ColorComponent"]["RGBAColor"][0], gameObject["ColorComponent"]["RGBAColor"][1],
						gameObject["ColorComponent"]["RGBAColor"][2], gameObject["ColorComponent"]["RGBAColor"][3]);
				}
			}
		}


	}

	void InitialisePrefab(PrefabData& p, GameObjectManager& manager, GameObject obj, nlohmann::ordered_json& array)
	{
		nlohmann::ordered_json j;
		p.name = manager.GetObjectName(obj);
		j["Name"] = p.name;

		if (manager.IsComponentActive<PhysicsComponent>(obj))
		{
			p.physics = manager.GetComponent<PhysicsComponent>(obj);
			j["PhysicsComponent"]["FrictionFactor"] = p.physics.frictionFactor_;
			j["PhysicsComponent"]["IsUsingExternalForces"] = p.physics.isUsingExternalForces_;
			j["PhysicsComponent"]["Mass"] = p.physics.mass_;
			j["PhysicsComponent"]["Velocity"] = { p.physics.velocity_.x,p.physics.velocity_.y };
		}

		if (manager.IsComponentActive<TransformComponent>(obj))
		{
			p.transform = manager.GetComponent<TransformComponent>(obj);
			j["TransformComponent"]["FollowParent"] = p.transform.followParent_;
			j["TransformComponent"]["LocalPosition"] = { p.transform.localPosition_.x,p.transform.localPosition_.y };
			j["TransformComponent"]["Parent"] = p.transform.parent_;
			j["TransformComponent"]["Position"] = { p.transform.position_.x, p.transform.position_.y };
			j["TransformComponent"]["Rotation"] = p.transform.rotation_;
			j["TransformComponent"]["Scale"] = { p.transform.scale_.x, p.transform.scale_.y };
			j["TransformComponent"]["Tag"] = p.transform.tag_;
		}

		if (manager.IsComponentActive<TextureComponent>(obj))
		{
			p.texture = manager.GetComponent<TextureComponent>(obj);
			j["TextureComponent"]["ModelReference"] = p.texture.GetModelRef();
			j["TextureComponent"]["ShaderReference"] = p.texture.GetShaderRef();
		}

		if (manager.IsComponentActive<CollisionComponent>(obj))
		{
			p.collision = manager.GetComponent<CollisionComponent>(obj);
		}

		if (manager.IsComponentActive<ColorComponent>(obj))
		{
			p.color = manager.GetComponent<ColorComponent>(obj);
			j["ColorComponent"]["ModelReference"] = p.color.GetModelRef();
			j["ColorComponent"]["ShaderReference"] = p.color.GetShaderRef();
			j["ColorComponent"]["RGBAColor"] = { p.color.GetColor().r,p.color.GetColor().g,
												p.color.GetColor().b,p.color.GetColor().a };
		}
		array["GameObjects"].push_back(j);
	}
}


