/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       game_object_manager.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the declaration of the GameObjectManager class which manages
			the lifecycle and components of game objects in the engine.
\log        11/09/24 - Created file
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

// Reference to the asset manager
#include "../Assets/asset_manager.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// Handle to represent an identifier to an element in the game object pool
	using GameObject = size_t;

	struct GameObjectData
	{
		bool active = false;
		std::string name = "";
		
		// for prefabs
		bool isInstancedFromPrefab = false;
		std::string prefabReference = "";
	};

	// This class manages the lifecycle and components of game objects.
	class GameObjectManager
	{
		public:
			// Parameterised constructor for GameObjectManager with default pool sizes and
			// reference to the component manager.
			GameObjectManager(ComponentManager& componentManager, EventManager& eventManager, 
				AssetManager& assetManager, size_t defaultSize = 1024);

			// Creates and returns a new game object identifier.
			GameObject CreateGameObject();

			// Destroys the specified game object
			void DestroyGameObject(GameObject gameObject);

			// Creates an instance of the specified prefab by name. This will
			// search the prefab map in asset manager and return
			// an instance of that prefab if found.
			GameObject CreatePrefabInstance(std::string const& name);

			// Update all instanced objects with the old prefab name to the new prefab name
			void UpdatePrefabNames(std::string const& oldPrefabName, std::string const& newPrefabName);

			// Creates a clone of an existing game object
			GameObject CreateClone(GameObject source);

			// Name of the game object stored in the pool.
			std::string const& GetObjectName(GameObject gameObject);

			// Rename game object
			void RenameObject(GameObject gameObject, std::string const& name);

			// Get game object details, primarily for prefab references
			GameObjectData& GetGameObjectData(GameObject gameObject);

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

			// Resizes the pool of game objects and components to the specified new size.
			bool ResizePool(size_t newSize);

			// Resets all game objects.
			void Reset();

			// Clears all game objects.
			void Clear();

		protected:
			// Pool for storing game objects.
			std::vector<GameObjectData> gameObjectPool_;

			// Marker for managing the current state of the object pool.
			size_t poolMarker_;

			// List of currently active game objects.
			std::vector<GameObject> activeGameObjects_;
			
			// Reference to the component manager
			ComponentManager& componentManager_;

			// Reference to the event manager
			EventManager& eventManager_;

			// Reference to the event manager
			AssetManager& assetManager_;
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
	eventManager_.Trigger<EventType::OnAddComponent>(
		std::make_pair(componentManager_.GetComponentName(std::type_index(typeid(T))), gameObject));
	return pool.GetObjectReference(gameObject);
}

template<typename T>
void Engine::GameObjectManager::RemoveComponent(GameObject gameObject)
{
	static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");
	ObjectPool<T>& pool = componentManager_.GetComponentPool<T>();
	eventManager_.Trigger<EventType::OnRemoveComponent>(
		std::make_pair(componentManager_.GetComponentName(std::type_index(typeid(T))), gameObject));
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