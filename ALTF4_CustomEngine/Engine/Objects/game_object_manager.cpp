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
	: poolMarker_(0), gameObjectLayers_(), componentManager_(componentManager), eventManager_(eventManager)
{
	gameObjectPool_.resize(defaultSize);
	activeGameObjects_.reserve(defaultSize);
	InitialiseDefaultLayers();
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
			eventManager_.Trigger<EventType::AddObject>(x);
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
		RemoveGameObjectFromAllLayers(gameObject);
		eventManager_.Trigger<EventType::RemoveObject>(gameObject);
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
			data.LockAll();
			componentManager_.CopyAllComponentsAtIndex(gameObject, prefabList_[x].second);
			//eventManager_.Trigger<EventType::AddObject>(x);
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
	eventManager_.Trigger<EventType::AddObject>(source);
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
	RemoveGameObjectFromAllLayers(gameObject);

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
			std::iter_swap(iterator, newIterator);
			++iterator;
		}
	}
	else
	{
		for (int x = moveCount; x < 0 ; ++x)
		{
			if (newIterator == activeGameObjects_.begin()) break;
			--newIterator;
			std::iter_swap(iterator, newIterator);
			--iterator;
		}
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
	// Reset all layers
	gameObjectLayers_.clear();
	InitialiseDefaultLayers();
	eventManager_.Trigger<EventType::ResetObject>("");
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
	// Reset all layers
	gameObjectLayers_.clear();
	InitialiseDefaultLayers();
	eventManager_.Trigger<EventType::ResetObject>("");
}

void Engine::GameObjectManager::Clear()
{
	poolMarker_ = 0;
	gameObjectLayers_.clear();
	activeGameObjects_.clear();
	gameObjectPool_.clear();
}

void Engine::GameObjectManager::InitialiseDefaultLayers()
{
	for (std::string const& layer : DEFAULT_RENDER_LAYERS)
	{
		AddLayer(layer);
	}

	//AddLayer("0:DefaultLayer");
	//AddLayer("1:Background");
	//AddLayer("2:Middleground");
	//AddLayer("3:Foreground");
	//AddLayer("4:BackInterface");
	//AddLayer("5:UserInterface");
	//AddLayer("6:FrontInterface");
	//AddLayer("7:Overlay");
	//AddLayer("8:Cursor");
}

void Engine::GameObjectManager::AddGameObjectToLayer(GameObject gameObject, std::string const& layerName)
{
	//auto it = gameObjectLayers_.find(layerName);
	//if (it != gameObjectLayers_.end())
	//{
		gameObjectLayers_[layerName].Add(gameObject);
		eventManager_.Trigger<EventType::AddObject>(gameObject);

	//}
	//else
	//{
	//	Window::Console::Log("Warning: Attempted to AddToLayer but layer does not exist, " + layerName);
	//}
}

void Engine::GameObjectManager::RemoveGameObjectFromLayer(GameObject gameObject, std::string const& layerName)
{
	auto it = gameObjectLayers_.find(layerName);
	if (it != gameObjectLayers_.end()) 
	{
		it->second.Remove(gameObject);
		eventManager_.Trigger<EventType::RemoveObject>(gameObject);
	}
	else
	{
		Window::Console::Log("Warning: Attempted to RemoveFromLayer but layer does not exist, " + layerName);
	}
}

void Engine::GameObjectManager::RemoveGameObjectFromAllLayers(GameObject gameObject)
{
	for (auto& [layerName, layer] : gameObjectLayers_) 
	{
		layer.Remove(gameObject);
	}
	eventManager_.Trigger<EventType::RemoveObject>(gameObject);
}

bool Engine::GameObjectManager::HasLayer(std::string const& layerName)
{
	auto it = gameObjectLayers_.find(layerName);
	return it != gameObjectLayers_.end();
}

void Engine::GameObjectManager::AddLayer(std::string const& layerName)
{
	gameObjectLayers_[layerName] = Layer();
}

void Engine::GameObjectManager::RemoveLayer(std::string const& layerName)
{
	auto it = gameObjectLayers_.find(layerName);
	if (it != gameObjectLayers_.end())
	{
		gameObjectLayers_.erase(it);
	}
	else
	{
		Window::Console::Log("Warning: Attempted to RemoveLayer but layer does not exist, " + layerName);
	}
}

void Engine::GameObjectManager::RemoveLayerGameObjects(std::string const& layerName)
{
	auto it = gameObjectLayers_.find(layerName);
	if (it != gameObjectLayers_.end())
	{
		gameObjectLayers_[layerName].Clear();
		eventManager_.Trigger<EventType::ResetObject>("");
	}
	else
	{
		Window::Console::Log("Warning: Attempted to RemoveLayer but layer does not exist, " + layerName);
	}
}

std::vector<std::string> Engine::GameObjectManager::GetLayersFromGameObject(GameObject gameObject)
{
	std::vector<std::string> layers;

	for (auto it = gameObjectLayers_.begin(); it != gameObjectLayers_.end(); ++it)
	{
		if (it->second.HasGameObject(gameObject))
		{
			layers.push_back(it->first);
		}
	}

	return layers;
}

std::string Engine::GameObjectManager::GetHighestRenderLayerFromGameObject(GameObject gameObject) const
{
	std::string layer;
	
	for (auto it = gameObjectLayers_.begin(); it != gameObjectLayers_.end(); ++it)
	{
		if (it->second.HasGameObject(gameObject))
		{
			for (auto it2 = DEFAULT_RENDER_LAYERS.begin(); it2 != DEFAULT_RENDER_LAYERS.end(); ++it2)
			{
				if (*it2 == it->first)
				{
					layer = it->first;
				}
			}
		}
	}

	return layer;
}

std::vector<Engine::GameObject> const& Engine::GameObjectManager::GetAllGameObjectsFromLayer(std::string layerName)
{
	auto it = gameObjectLayers_.find(layerName);
	if (it != gameObjectLayers_.end())
	{
		return it->second.GetAllGameObjects();
	}
	else
	{
		// Window::Console::Log("Attempted to GetAllGameObjectsFromLayer but layer does not exist, " + layerName);
		return emptyVector;
	}
}

std::vector<Engine::GameObject> Engine::GameObjectManager::GetAllGameObjectsFromActiveLayers()
{
	std::vector<Engine::GameObject> gameObjects;

	for (auto const& [layerName, layer] : gameObjectLayers_)
	{
		if (layer.IsLayerActive() == false) continue;

		for (GameObject const& id : layer.GetAllGameObjects())
		{
			if (std::find(gameObjects.begin(), gameObjects.end(), id) == gameObjects.end())
			{
				gameObjects.push_back(id);
			}
		}
	}

	std::sort(gameObjects.begin(), gameObjects.end());
	return gameObjects;
}

void Engine::GameObjectManager::EnableLayer(std::string layerName, bool active)
{
	auto it = gameObjectLayers_.find(layerName);
	if (it != gameObjectLayers_.end())
	{
		it->second.EnableLayer(active);
	}
}

bool Engine::GameObjectManager::IsLayerActive(std::string layerName)
{
	auto it = gameObjectLayers_.find(layerName);
	if (it != gameObjectLayers_.end())
	{
		return it->second.IsLayerActive();
	}
	else
	{
		return true;
	}
}

std::unordered_map<std::string, Engine::Layer> const& Engine::GameObjectManager::GetLayers() const
{
	return gameObjectLayers_;
}

//int Engine::GameObjectManager::GetLayerPriority(std::string const& layerName) const
//{
//	auto it = gameObjectLayers_.find(layerName);
//	if (it != gameObjectLayers_.end())
//	{
//		return it->second.priority;
//	}
//	
//	Window::Console::Log("Warning: Attempted to GetLayerPriority but layer does not exist, " + layerName);
//	return -1;
//}
//
//void Engine::GameObjectManager::SetLayerPriority(std::string const& layerName, int priority)
//{
//	auto it = gameObjectLayers_.find(layerName);
//	if (it != gameObjectLayers_.end())
//	{
//		gameObjectLayers_[layerName].priority = priority;
//	}
//	else
//	{
//		Window::Console::Log("Warning: Attempted to SetLayerPriority but layer does not exist, " + layerName);
//	}
//}

// Add an game object to the layer
void Engine::Layer::Add(GameObject obj)
{
	auto it = std::find(gameObjects_.begin(), gameObjects_.end(), obj);
	// ensure no duplicates
	if (it == gameObjects_.end())
	{
		gameObjects_.push_back(obj);
	}
}

// Remove a game object from the layer
void Engine::Layer::Remove(GameObject obj)
{
	auto it = std::find(gameObjects_.begin(), gameObjects_.end(), obj);
	if (it == gameObjects_.end()) return;
	gameObjects_.erase(it);
}

// Get all game objects in the layer
std::vector<Engine::GameObject> const& Engine::Layer::GetAllGameObjects() const
{
	return gameObjects_;
}

void Engine::Layer::Clear()
{
	gameObjects_.clear();
}

bool Engine::Layer::HasGameObject(GameObject obj) const
{
	auto it = std::find(gameObjects_.begin(), gameObjects_.end(), obj);
	return (it != gameObjects_.end());
}

void Engine::Layer::EnableLayer(bool active)
{
	isActive = active;
}

bool Engine::Layer::IsLayerActive() const
{
	return isActive;
}

// set all the lock flags to true
void Engine::GameObjectData::LockAll()
{
	lockPhysics = lockTransform = lockTexture =
		lockColor = lockCollision = lockLogic =
		lockCamera = lockAnimation = lockAudio =
		lockText = lockData = lockAI = lockParticle = 
		lockLight = true;
}

// resets the game object data
void Engine::GameObjectData::Reset()
{
	active = false;
	name = "";
	layers.clear();

	isAPrefab = false;
	isPrefabRenamed = false;
	oldName = "";

	isPrefabInstance = false;
	prefabName = "";
	lockPhysics = lockTransform = lockTexture =
		lockColor = lockCollision = lockLogic =
		lockCamera = lockAnimation = lockAudio =
		lockText = lockData = lockAI = lockParticle = 
		lockLight = false;
}
