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
	gameObjectPool_.resize(defaultSize);
	activeGameObjects_.reserve(defaultSize);
}

Engine::GameObject Engine::GameObjectManager::CreateGameObject()
{
	for (size_t x = poolMarker_; x < gameObjectPool_.size(); ++x)
	{
		if (gameObjectPool_[x].active == false)
		{
			// componentManager_.RemoveAllComponentsAtIndex(x);
			gameObjectPool_[x].Reset();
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
	gameObjectPool_[gameObject].Reset();
	if (poolMarker_ > gameObject) poolMarker_ = gameObject;

	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it != activeGameObjects_.end())
	{
		activeGameObjects_.erase(it);
	}
}

Engine::GameObject Engine::GameObjectManager::CreatePrefabInstance(std::string const& name)
{
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		if (prefabList_[x].first == name)
		{
			GameObject gameObject = CreateGameObject();
			GameObjectData& data = gameObjectPool_[gameObject];
			data.name = name + "_Instance";
			data.isAPrefab = false;
			data.isPrefabInstance = true;
			data.prefabName = name;
			data.lockPhysics = data.lockTransform = data.lockTexture = 
				data.lockColor = data.lockCollision = data.lockLogic = true;
			componentManager_.CopyAllComponentsAtIndex(gameObject, prefabList_[x].second);
			return gameObject;
		}
	}
		
	THROW_ERROR("Attempted to make an instance of a prefab that is not registered.");	
}

Engine::GameObject Engine::GameObjectManager::CreateClone(GameObject source)
{
	GameObject gameObject = CreateGameObject();
	gameObjectPool_[gameObject] = gameObjectPool_[source];
	gameObjectPool_[gameObject].name += "_Clone";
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

	gameObjectPool_[gameObject].isAPrefab = true;
	gameObjectPool_[gameObject].name = name;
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
			gameObjectPool_[prefabList_[x].second].Reset();
			prefabList_.erase(prefabList_.begin() + x);		
			return;
		}
	}

	THROW_ERROR("Attempted to delete a prefab that is not registered.");
}

Engine::GameObject Engine::GameObjectManager::GetPrefabIdentifier(std::string const& name)
{
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		if (prefabList_[x].first == name)
		{
			return prefabList_[x].second;
		}
	}

	THROW_ERROR("Failed to find prefab with the name: " + name);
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

std::string const& Engine::GameObjectManager::GetObjectName(GameObject gameObject) const
{
	return gameObjectPool_[gameObject].name;
}

bool Engine::GameObjectManager::IsPrefabInstanced(GameObject gameObject)
{
	return gameObjectPool_[gameObject].isPrefabInstance;
}

Engine::GameObjectData& Engine::GameObjectManager::GetObjectData(GameObject gameObject)
{
	return gameObjectPool_[gameObject];
}

void Engine::GameObjectManager::RenamePrefab(GameObject gameObject, std::string const& name)
{
	for (size_t x = 0; x < prefabList_.size(); ++x)
	{
		if (prefabList_[x].second == gameObject)
		{
			// save the prefab previous name if is it getting renamed
			if (gameObjectPool_[gameObject].isPrefabRenamed == false)
			{
				gameObjectPool_[gameObject].isPrefabRenamed = true;
				gameObjectPool_[gameObject].oldName = gameObjectPool_[gameObject].name;
			}

			prefabList_[x].first = name;
			gameObjectPool_[gameObject].name = name;
		}
	}
}

void Engine::GameObjectManager::RenameObject(GameObject gameObject, std::string const& name)
{
	gameObjectPool_[gameObject].name = name;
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

void Engine::GameObjectManager::SwapActivePositions(GameObject target, int moveCount)
{
	auto iterator = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), target);
	
	// No move
	if (moveCount == 0) return;

	if (iterator == activeGameObjects_.end())
	{
		THROW_ERROR("Target GameObject is not active or out of range: " + std::to_string(target));
	}

	auto newIterator = iterator;

	if (moveCount > 0)
	{
		for (int x = 0; x < moveCount; ++x)
		{
			if (newIterator == activeGameObjects_.end() - 1) break;
			++newIterator;
		}
	}
	else
	{
		for (int x = moveCount; x < 0 ; ++x)
		{
			if (newIterator == activeGameObjects_.begin()) break;
			--newIterator;
		}
	}

	if (newIterator != iterator)
	{
		std::iter_swap(iterator, newIterator);
	}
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

	gameObjectPool_.resize(newSize);
	activeGameObjects_.reserve(newSize);
	componentManager_.ResizePools(newSize);
	return true;
}

void Engine::GameObjectManager::ResetActiveObjects()
{
	for (size_t gameObject : activeGameObjects_)
	{
		componentManager_.RemoveAllComponentsAtIndex(gameObject);
		gameObjectPool_[gameObject].Reset();
		if (poolMarker_ > gameObject) poolMarker_ = gameObject;
	}

	activeGameObjects_.clear();
}

void Engine::GameObjectManager::ResetPrefabs()
{
	for (auto [prefabName, prefabId] : prefabList_)
	{
		componentManager_.RemoveAllComponentsAtIndex(prefabId);
		gameObjectPool_[prefabId].Reset();
		if (poolMarker_ > prefabId) poolMarker_ = prefabId;
	}

	prefabList_.clear();
}

void Engine::GameObjectManager::Reset()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
	for (auto& item : gameObjectPool_)
	{
		item.Reset();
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
}