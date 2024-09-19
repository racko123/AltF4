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
#include "../../../Precompiled/pch.hpp"

// Reference to the component manager
#include "../Components/component_manager.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// Handle to represent an identifier to an element in the game object pool
	using GameObject = size_t;

	// This class manages the lifecycle and components of game objects.
	class GameObjectManager
	{
		public:
			// Parameterised constructor for GameObjectManager with default pool sizes and
			// reference to the component manager.
			GameObjectManager(ComponentManager& componentManager, size_t defaultSize);

			// Creates and returns a new game object identifier.
			GameObject CreateGameObject();

			// Destroys the specified game object
			void DestroyGameObject(GameObject gameObject);

			// Creates a new instance of the specified game object.
			GameObject CreateInstance(GameObject source);

			// Marks the specified game object as a prefab. Marked game objects will remain 
			// in the pool but will not be considered active for updates in the system.
			void MarkGameObjectAsPrefab(GameObject gameObject);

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
			std::vector<GameObject> gameObjectPool_;
			// Marker for managing the current state of the object pool.
			size_t poolMarker_;
			// List of currently active game objects.
			std::vector<GameObject> activeGameObjects_;
			// Reference to the component manager
			ComponentManager& componentManager_;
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
	return pool.GetObjectReference(gameObject);
}

template<typename T>
void Engine::GameObjectManager::RemoveComponent(GameObject gameObject)
{
	static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");

	ObjectPool<T>& pool = componentManager_.GetComponentPool<T>();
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

#endif __GAME_OBJECT_MANAGER__