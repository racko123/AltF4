/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       game_object_manager.cpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the definitions of the GameObjectManager class which manages
			the lifecycle and components of game objects in the engine.
\log        11/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "game_object_manager.hpp"

//===================//
//  DEFINITIONS
//===================//

Engine::GameObjectManager::GameObjectManager(ComponentManager& componentManager, 
	EventManager& eventManager, AssetManager& assetManager, size_t defaultSize)
	: poolMarker_(1), componentManager_(componentManager), eventManager_(eventManager), assetManager_(assetManager)
{
	gameObjectPool_.resize(defaultSize);
	activeGameObjects_.reserve(defaultSize);
}

Engine::GameObject Engine::GameObjectManager::CreateGameObject()
{
	for (size_t x = poolMarker_; x < gameObjectPool_.size(); ++x)
	{
		if (gameObjectPool_[x].active == false)
		{
			gameObjectPool_[x] = GameObjectData(); // reset data
			gameObjectPool_[x].active = true;
			gameObjectPool_[x].name = "NewGameObject_" + std::to_string(x);
			poolMarker_ = x + 1;
			activeGameObjects_.push_back(x);
			return x;
		}
	}

	THROW_ERROR("No available game objects left in the pool.");
}

void Engine::GameObjectManager::DestroyGameObject(GameObject gameObject)
{
	componentManager_.RemoveAllComponentsAtIndex(gameObject);
	gameObjectPool_[gameObject] = GameObjectData();
	poolMarker_ = gameObject;

	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it != activeGameObjects_.end())
	{
		activeGameObjects_.erase(it);
	}
}

Engine::GameObject Engine::GameObjectManager::CreatePrefabInstance(std::string const& name)
{
	if (assetManager_.IsPrefabRegistered(name) == true)
	{
		Prefab const& prefab = assetManager_.GetPrefab(name);
		GameObject gameObject = CreateGameObject();
		gameObjectPool_[gameObject] = GameObjectData(); // reset data
		gameObjectPool_[gameObject].name = name + "_Instance";
		gameObjectPool_[gameObject].isInstancedFromPrefab = true;
		gameObjectPool_[gameObject].prefabReference = name;

		for (std::string const& componentName : prefab.activeComponents)
		{
			if (componentName == "PhysicsComponent")
			{
				AddComponent<PhysicsComponent>(gameObject) = prefab.physicsComponent;
			}
			else if (componentName == "TransformComponent")
			{
				AddComponent<TransformComponent>(gameObject) = prefab.transformComponent;
			}
			else if (componentName == "TextureComponent")
			{
				AddComponent<TextureComponent>(gameObject) = prefab.textureComponent;
			}
			else if (componentName == "CollisionComponent")
			{
				AddComponent<CollisionComponent>(gameObject) = prefab.collisionComponent;
			}
			else if (componentName == "ColorComponent")
			{
				AddComponent<ColorComponent>(gameObject) = prefab.colorComponent;
			}
			else if (componentName == "LogicComponent")
			{
				AddComponent<LogicComponent>(gameObject) = prefab.logicComponent;
			}
		}

		return gameObject;
	}
		
	THROW_ERROR("Attempted to make an instance of a prefab that is not registered.");	
}

void Engine::GameObjectManager::UpdatePrefabNames(std::string const& oldPrefabName, std::string const& newPrefabName)
{
	for (GameObjectData& data : gameObjectPool_)
	{
		if (data.prefabReference == oldPrefabName)
		{
			if (newPrefabName == "")
			{
				data.isInstancedFromPrefab = false;
			}

			data.prefabReference = newPrefabName;
		}
	}
}

Engine::GameObject Engine::GameObjectManager::CreateClone(GameObject source)
{
	GameObject gameObject = CreateGameObject();
	gameObjectPool_[gameObject].name = gameObjectPool_[source].name;
	componentManager_.CopyAllComponentsAtIndex(gameObject, source);
	return gameObject;
}

std::string const& Engine::GameObjectManager::GetObjectName(GameObject gameObject)
{
	return gameObjectPool_[gameObject].name;
}

void Engine::GameObjectManager::RenameObject(GameObject gameObject, std::string const& name)
{
	gameObjectPool_[gameObject].name = name;
}

Engine::GameObjectData& Engine::GameObjectManager::GetGameObjectData(GameObject gameObject)
{
	return gameObjectPool_[gameObject];
}

Engine::GameObject Engine::GameObjectManager::FindGameObjectByName(std::string const& name)
{
	for (size_t x{}; x < activeGameObjects_.size(); ++x)
	{
		if (gameObjectPool_[activeGameObjects_[x]].name == name)
		{
			return activeGameObjects_[x];
		}
	}

	THROW_ERROR("Failed to find game object with the name: " + name);
}

bool Engine::GameObjectManager::IsGameObjectActive(GameObject identifier) const
{
	auto it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), identifier);
	return it != activeGameObjects_.end();
}

std::vector<Engine::GameObject> const& Engine::GameObjectManager::GetAllActiveGameObjects() const
{
	return activeGameObjects_;
}

bool Engine::GameObjectManager::ResizePool(size_t newSize)
{
	if (gameObjectPool_.size() >= newSize)
	{
		return false;
	}

	gameObjectPool_.resize(newSize);
	activeGameObjects_.reserve(newSize);
	componentManager_.ResizePools(newSize);
	return true;
}

void Engine::GameObjectManager::Reset()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
	for (auto& obj : gameObjectPool_)
	{
		obj = GameObjectData();
	}

	// Reset components
	componentManager_.Reset();
}

void Engine::GameObjectManager::Clear()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
	gameObjectPool_.clear();
}