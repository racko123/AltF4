/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       game_object_manager.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the declaration of the GameObjectManager class which manages
			the lifecycle and components of game objects in the engine.
\log        11/09/24 - Created file
			26/10/24 - Extended support for prefab objects
			02/11/24 - Added layering system
*/
//========================================================================================//

// Header Guard
#ifndef __GAME_OBJECT_MANAGER__
#define __GAME_OBJECT_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Reference to the component manager
#include "../Components/component_manager.hpp"

// Reference to the event manager
#include "../Events/event_manager.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// Handle to represent an identifier to an element in the game object pool
	using GameObject = size_t;

	// Represents the data for the game object that includes prefab information
	struct GameObjectData
	{
		bool active{ false };
		std::string name{};
		std::vector<std::string> layers;

		// Prefab properties
		bool isAPrefab{ false };
		bool isPrefabRenamed{ false };
		std::string oldName{};

		// Instances properties
		bool isPrefabInstance{ false };
		std::string prefabName{};

		// Locks (Can be converted to flag)
		bool lockTransform{ false };
		bool lockPhysics{ false };
		bool lockTexture{ false };
		bool lockParticle{ false };
		bool lockColor{ false };
		bool lockCollision{ false };
		bool lockLogic{ false };
		bool lockData{ false };
		bool lockCamera{ false };
		bool lockAudio{ false };
		bool lockAnimation{ false };
		bool lockForces{ false };
		bool lockTimer{ false };
		bool lockText{ false };
		bool lockAI{ false };
		bool lockLight{ false };

		// set all the lock flags to true
		void LockAll();

		// resets the game object data
		void Reset();
	};

	// Layer class
	class Layer
	{
	public:
		// Add an game object to the layer
		void Add(GameObject obj);

		// Remove a game object from the layer
		void Remove(GameObject obj);

		// Get all game objects in the layer
		std::vector<GameObject> const& GetAllGameObjects() const;

		// Clears all game objects from layer
		void Clear();

		// Check if layer contains game object
		bool HasGameObject(GameObject obj) const;

		// Enable or disable the layer (note that it only affects graphics system)
		void EnableLayer(bool active = true);

		// Check if layer is active
		bool IsLayerActive() const;

		// Priority for the layer, higher value = higher priority
		// int priority;

	private:
		// flag to check if layer is active
		bool isActive = true;

		// vector of objects for that layer
		std::vector<GameObject> gameObjects_;
	};

	// This class manages the lifecycle and components of game objects.
	class GameObjectManager
	{
	public:
		// Parameterised constructor for GameObjectManager with default pool sizes and
		// reference to the component manager.
		GameObjectManager(ComponentManager& componentManager, EventManager& eventManager,
			size_t defaultSize = 1024);

		// Creates and returns a new game object identifier.
		GameObject CreateGameObject();

		// Destroys the specified game object
		void DestroyGameObject(GameObject gameObject);

		// Creates a new instance of the specified game object by name. This will
		// search the prefab list for the game object source if available and return
		// an new instance of that game object.
		GameObject CreatePrefabInstance(std::string const& name);

		// Creates a clone of the specified game object.
		GameObject CreateClone(GameObject source);

		// Marks the specified game object as a prefab. Marked game objects will remain 
		// in the pool but will not be considered active for updates in the system.
		// Note that if you register a prefab with the same name, the previous prefab
		// registered will be discarded. This may lead to unexpected results.
		void RegisterPrefab(std::string const& name, GameObject gameObject);

		// Delete prefab from registry. Note that this does not delete the prefab file
		void DeletePrefab(GameObject source);

		// Returns an identifier to the prefab
		GameObject GetPrefabIdentifier(std::string const& name);

		// Returns true if prefab with that name is registered in the game object manager.
		bool IsPrefabRegistered(std::string const& name);

		// Returns the name of the game object stored in the pool.
		std::string const& GetObjectName(GameObject gameObject) const;

		// Returns true if the game object reference is an instance of a prefab.
		bool IsPrefabInstanced(GameObject gameObject);

		// Returns the game object data in the pool.
		GameObjectData& GetObjectData(GameObject gameObject);

		// Rename prefab
		void RenamePrefab(GameObject gameObject, std::string const& name);

		// Rename game object
		void RenameObject(GameObject gameObject, std::string const& name);

		// Adds a specified component to the game object.
		template<typename T>
		T& AddComponent(GameObject gameObject);

		// Removes the specified component from the game object.
		template<typename T>
		void RemoveComponent(GameObject gameObject);

		// Checks if the game object has the specified component.
		template<typename T>
		bool IsComponentActive(GameObject gameObject);

		// Returns a reference to the specified component from the game object.
		template<typename T>
		T& GetComponent(GameObject gameObject);

		// Copies the specified component from the source game object to the destination game object.
		template<typename T>
		void CopyComponent(GameObject destination, GameObject source);

		// Get the first object in the memory with the name
		GameObject FindGameObjectByName(std::string const& name);

		// Returns true if the game objet is active.
		bool IsGameObjectActive(GameObject identifier) const;

		// Returns a constant reference to the list of all active game objects.
		std::vector<GameObject> const& GetAllActiveGameObjects() const;

		// Moves the position of the target in the active game object list.
		// moveCount refers to the amount of steps to take.
		// If you want to move the target towards the front of the list, use a negative value.
		// If you want to move the target towards the back of the list, use a positive value.
		// If the value given exceeds the size of the list, the target will be placed at either
		// end of the list instead depending if it is a positive or negative value.
		void SwapActivePositions(GameObject target, int moveCount);

		// Returns the prefab list
		std::vector<std::pair<std::string, GameObject>> const& GetPrefabList() const;

		// Resizes the pool of game objects and components to the specified new size.
		bool ResizePool(size_t newSize);

		// Resets all game objects. (Excluding Prefabs)
		void ResetActiveObjects();

		// Reset all prefabs
		void ResetPrefabs();

		// Resets all game objects. (Including Prefabs)
		void Reset();

		// Clears all game objects.
		void Clear();

		////////////
		// LAYERS //
		////////////

		// Adds the default layers that are built-in the engine
		void InitialiseDefaultLayers();

		// Add an game object to a specialised layer by name
		void AddGameObjectToLayer(GameObject gameObject, std::string const& layerName);

		// Remove game object from the specialised layer by name
		void RemoveGameObjectFromLayer(GameObject gameObject, std::string const& layerName);

		// Remove game object from all layers
		void RemoveGameObjectFromAllLayers(GameObject gameObject);

		// Checks if layer exist in the layer map
		bool HasLayer(std::string const& layerName);

		// Add a new layer, creates an empty vector
		void AddLayer(std::string const& layerName);

		// Remove the layer, include the vector stored
		void RemoveLayer(std::string const& layerName);

		// Remove all objects from layer
		void RemoveLayerGameObjects(std::string const& layerName);

		// Get the list of layers the game object reside in
		std::vector<std::string> GetLayersFromGameObject(GameObject gameObject);

		// Get the top highest layer (last layer for rendering for the game object)
		std::string GetHighestRenderLayerFromGameObject(GameObject gameObject) const;

		// Get all game objects from the specified layer
		std::vector<GameObject> const& GetAllGameObjectsFromLayer(std::string layerName);

		// Get all game objects from only active layers
		std::vector<GameObject> GetAllGameObjectsFromActiveLayers();

		// Enables or disables the layer
		void EnableLayer(std::string layerName, bool active = true);

		// Check if the layer is hidden or active
		bool IsLayerActive(std::string layerName);

		// Get a reference to game object layers
		// Meant for serialisation or editor
		std::unordered_map<std::string, Layer> const& GetLayers() const;

		// Get priority from the layer
		// int GetLayerPriority(std::string const& layerName) const;
		// 
		// // Set priority to the layer
		// void SetLayerPriority(std::string const& layerName, int priority);

	protected:
		// Pool for storing game objects.
		std::vector<GameObjectData> gameObjectPool_;

		// Marker for managing the current state of the object pool.
		size_t poolMarker_;

		// List of currently active game objects.
		std::vector<GameObject> activeGameObjects_;

		// Stores the list of prefabs
		std::vector<std::pair<std::string, GameObject>> prefabList_;

		// Game Object Layering System
		std::vector<GameObject> emptyVector{}; // empty reference placeholder
		std::unordered_map<std::string, Layer> gameObjectLayers_;

		// Reference to the component manager
		ComponentManager& componentManager_;

		// Reference to the event manager
		EventManager& eventManager_;
	};
}

//===================//
//  DEFINITIONS
//===================//

template<typename T>
T& Engine::GameObjectManager::AddComponent(GameObject gameObject)
{
	static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");

	ObjectPool<T>& pool = componentManager_.GetComponentPool<T>();
	pool.CreateObjectAtIndex(gameObject);
	if (GetObjectData(gameObject).isAPrefab == true)
	{
		pool.MarkObject(gameObject);
	}
	else
	{
		eventManager_.Trigger<EventType::OnAddComponent>(
			std::make_pair(componentManager_.GetComponentName(std::type_index(typeid(T))), gameObject));
	}
	return pool.GetObjectReference(gameObject);
}

template<typename T>
void Engine::GameObjectManager::RemoveComponent(GameObject gameObject)
{
	static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");
	ObjectPool<T>& pool = componentManager_.GetComponentPool<T>();
	if (GetObjectData(gameObject).isAPrefab == false)
	{
		eventManager_.Trigger<EventType::OnRemoveComponent>(
			std::make_pair(componentManager_.GetComponentName(std::type_index(typeid(T))), gameObject));
	}
	pool.DestroyObject(gameObject);
}

template<typename T>
bool Engine::GameObjectManager::IsComponentActive(GameObject gameObject)
{
	static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");

	ObjectPool<T>& pool = componentManager_.GetComponentPool<T>();
	return pool.IsObjectActive(gameObject);
}

template<typename T>
T& Engine::GameObjectManager::GetComponent(GameObject gameObject)
{
	ObjectPool<T>& pool = componentManager_.GetComponentPool<T>();
	return pool.GetObjectReference(gameObject);
}

template<typename T>
void Engine::GameObjectManager::CopyComponent(GameObject destination, GameObject source)
{
	ObjectPool<T>& pool = componentManager_.GetComponentPool<T>();
	pool.GetObjectReference(destination) = pool.GetObjectReference(source);
}

#endif// __GAME_OBJECT_MANAGER__