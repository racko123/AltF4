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
	EventManager& eventManager, size_t defaultSize)
	: poolMarker_(0), componentManager_(componentManager), eventManager_(eventManager)
{
	gameObjectPool_.resize(defaultSize, false);
	gameObjectNames_.resize(defaultSize, "UNASSIGNED");
	activeGameObjects_.reserve(defaultSize);
}

Engine::GameObject Engine::GameObjectManager::CreateGameObject()
{
	for (size_t x = poolMarker_; x < gameObjectPool_.size(); ++x)
	{
		if (gameObjectPool_[x] == 0)
		{
			gameObjectPool_[x] = true;
			gameObjectNames_[x] = "NewGameObject_" + std::to_string(x);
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
	gameObjectNames_[gameObject] = "";
	gameObjectPool_[gameObject] = false;
	poolMarker_ = gameObject;

	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it != activeGameObjects_.end())
	{
		activeGameObjects_.erase(it);
	}
}

Engine::GameObject Engine::GameObjectManager::CreateInstanceByName(std::string const& name)
{
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		if (prefabList_[x].first == name)
		{
			GameObject gameObject = CreateGameObject();
			gameObjectNames_[gameObject] = name;
			componentManager_.CopyAllComponentsAtIndex(gameObject, prefabList_[x].second);
			return gameObject;
		}
	}
		
	THROW_ERROR("Attempted to make an instance of a prefab that is not registered.");	
}

Engine::GameObject Engine::GameObjectManager::CreateInstance(GameObject source)
{
	GameObject gameObject = CreateGameObject();
	gameObjectNames_[gameObject] = gameObjectNames_[source];
	componentManager_.CopyAllComponentsAtIndex(gameObject, source);
	return gameObject;
}

void Engine::GameObjectManager::RegisterPrefab(std::string const& name, GameObject gameObject)
{
	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it == activeGameObjects_.end())
	{
		THROW_ERROR("Attempted to make a prefab of an inactive object.");
	}

	activeGameObjects_.erase(it);	
	componentManager_.MarkAllComponentsAtIndex(gameObject);

	// Discard the previous prefab if it already exist in the system
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		if (prefabList_[x].first == name)
		{
			DestroyGameObject(prefabList_[x].second);
			prefabList_[x].second = gameObject;
		}
	}

	gameObjectNames_[gameObject] = name;
	prefabList_.push_back(std::make_pair(name, gameObject));
}

void Engine::GameObjectManager::DeletePrefab(GameObject source)
{
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		auto& prefab = prefabList_[x];

		if (prefab.second == source)
		{
			DestroyGameObject(prefab.second);
			gameObjectNames_[prefabList_[x].second] = "";
			prefabList_.erase(prefabList_.begin() + x);		
			return;
		}
	}

	THROW_ERROR("Attempted to delete a prefab that is not registered.");
}

bool Engine::GameObjectManager::IsPrefabRegistered(std::string const& name)
{
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		if (prefabList_[x].first == name)
		{
			return true;
		}
	}

	return false;
}

std::string const& Engine::GameObjectManager::GetObjectName(GameObject gameObject)
{
	return gameObjectNames_[gameObject];
}

void Engine::GameObjectManager::RenamePrefab(GameObject gameObject, std::string const& name)
{
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		if (prefabList_[x].second == gameObject)
		{
			prefabList_[x].first = name;
			gameObjectNames_[gameObject] = name;
		}
	}
}

void Engine::GameObjectManager::RenameObject(GameObject gameObject, std::string const& name)
{
	gameObjectNames_[gameObject] = name;
}

Engine::GameObject Engine::GameObjectManager::FindGameObjectByName(std::string const& name)
{
	for (size_t x{}; x < activeGameObjects_.size(); ++x)
	{
		if (gameObjectNames_[activeGameObjects_[x]] == name)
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

std::vector<std::pair<std::string, Engine::GameObject>> const& Engine::GameObjectManager::GetPrefabList() const
{
	return prefabList_;
}

bool Engine::GameObjectManager::ResizePool(size_t newSize)
{
	if (gameObjectPool_.size() >= newSize)
	{
		return false;
	}

	gameObjectPool_.resize(newSize, false);
	gameObjectNames_.resize(newSize, "UNASSIGNED");
	activeGameObjects_.reserve(newSize);
	componentManager_.ResizePools(newSize);
	return true;
}

void Engine::GameObjectManager::Reset()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
	for (char& flag : gameObjectPool_)
	{
		flag = false;
	}
	for (std::string& name : gameObjectNames_)
	{
		name = "UNASSIGNED";
	}

	prefabList_.clear();
	
	// Reset components
	componentManager_.Reset();
}

void Engine::GameObjectManager::Clear()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
	gameObjectPool_.clear();
	gameObjectNames_.clear();
}