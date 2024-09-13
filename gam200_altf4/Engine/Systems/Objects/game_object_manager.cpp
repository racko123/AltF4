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

Engine::GameObjectManager::GameObjectManager(ComponentManager& componentManager, size_t defaultSize)
	: gameObjectPool_(defaultSize), poolMarker_(0), componentManager_(componentManager)
{
	activeGameObjects_.reserve(defaultSize);
}

Engine::GameObject Engine::GameObjectManager::CreateGameObject()
{
	for (size_t x = poolMarker_; x < gameObjectPool_.size(); ++x)
	{
		if (gameObjectPool_[x] == false)
		{
			gameObjectPool_[x] = true;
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
	gameObjectPool_[gameObject] = false;
	poolMarker_ = gameObject;

	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it != activeGameObjects_.end())
	{
		activeGameObjects_.erase(it);
	}
}

Engine::GameObject Engine::GameObjectManager::CreateInstance(GameObject source)
{
	GameObject gameObject = CreateGameObject();
	componentManager_.CopyAllComponentsAtIndex(gameObject, source);
	return gameObject;
}

void Engine::GameObjectManager::MarkGameObjectAsPrefab(GameObject gameObject)
{
	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it == activeGameObjects_.end())
	{
		THROW_ERROR("Attempted to make a prefab of an inactive object.");
	}

	activeGameObjects_.erase(it);
	componentManager_.MarkAllComponentsAtIndex(gameObject);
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
}

void Engine::GameObjectManager::Clear()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
	gameObjectPool_.clear();
}