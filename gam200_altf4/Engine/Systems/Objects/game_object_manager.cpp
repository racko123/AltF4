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

Engine::GameObject Engine::GameObjectManager::createGameObject()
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

void Engine::GameObjectManager::destroyGameObject(GameObject gameObject)
{
	componentManager_.removeAllComponentsOfIndex(gameObject);
	gameObjectPool_[gameObject] = false;
	poolMarker_ = gameObject;

	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it != activeGameObjects_.end())
	{
		activeGameObjects_.erase(it);
	}
}

Engine::GameObject Engine::GameObjectManager::createInstance(GameObject source)
{
	GameObject gameObject = createGameObject();
	componentManager_.copyAllComponentsOfIndex(gameObject, source);
	return gameObject;
}

void Engine::GameObjectManager::markGameObjectAsPrefab(GameObject gameObject)
{
	std::vector<size_t>::iterator it = std::find(activeGameObjects_.begin(), activeGameObjects_.end(), gameObject);
	if (it != activeGameObjects_.end())
	{
		activeGameObjects_.erase(it);
	}

	componentManager_.markAllComponentsOfIndex(gameObject);
}

std::vector<Engine::GameObject> const& Engine::GameObjectManager::getAllActiveGameObjects() const
{
	return activeGameObjects_;
}

bool Engine::GameObjectManager::resizePool(size_t newSize)
{
	if (gameObjectPool_.size() >= newSize)
	{
		return false;
	}

	gameObjectPool_.resize(newSize);
	activeGameObjects_.reserve(newSize);
	componentManager_.resizePools(newSize);
	return true;
}

void Engine::GameObjectManager::reset()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
}

void Engine::GameObjectManager::clear()
{
	poolMarker_ = 0;
	activeGameObjects_.clear();
	gameObjectPool_.clear();
}