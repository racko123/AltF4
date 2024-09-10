/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       object_manager.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations...
\log        10/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __OBJECT_MANAGER__
#define __OBJECT_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../pch.hpp"

// Object manager
#include "entity_manager.hpp"

// Component manager
#include "component_manager.hpp"

//===================//
//  DECLARATIONS
//===================//

using Object = size_t;
using Prefab = size_t;

template<size_t SIZE>
class ObjectManager
{
	public:
		ObjectManager();

		Object createObject();
		Prefab createPrefab();

		void destroyObject(Object object);

		Prefab markObjectAsPrefab(Object object);

		Object createObjectInstance(Prefab target);

		template<typename T>
		void registerComponent();

		template<typename T>
		T& addComponent(Object object);

		template<typename T>
		T& getComponent(Object object);

		template<typename T>
		bool hasComponent(Object object);

		template<typename T>
		void removeComponent(Object object);

		template<typename T>
		void copyComponent(Object object, Object target);

		template<typename T>
		std::vector<T>& getComponents();

		template<typename T>
		ComponentPool<T, SIZE>& getComponentPool();

		std::vector<size_t> const& getAllActiveIndexes() const;

		void reset();

	protected:
		std::unique_ptr<EntityManager<SIZE>> entityManager;
		std::unique_ptr<ComponentManager<SIZE>> componentManager;
};

//===================//
//  DEFINITIONS
//===================//

template<size_t SIZE>
ObjectManager<SIZE>::ObjectManager()
{
	componentManager = std::make_unique<ComponentManager<SIZE>>();
	entityManager = std::make_unique<EntityManager<SIZE>>();
}

template<size_t SIZE>
Object ObjectManager<SIZE>::createObject()
{
	return entityManager->newEntity();
}

template<size_t SIZE>
Object ObjectManager<SIZE>::createPrefab()
{
	Object object = entityManager->newEntity();
	entityManager->markEntity(object);
	return object;
}

template<size_t SIZE>
void ObjectManager<SIZE>::destroyObject(Object object)
{
	entityManager->deleteEntity(object);
	componentManager->disableComponents(object);
}

template<size_t SIZE>
Prefab ObjectManager<SIZE>::markObjectAsPrefab(Object object)
{
	entityManager->markEntity(object);
	componentManager->markComponentsOfIndex(object);
	return object;
}

template<size_t SIZE>
Object ObjectManager<SIZE>::createObjectInstance(Prefab source)
{
	if (entityManager->isEntityActive(source) == false)
	{
		THROW_ERROR("Source object is not active.");
	}

	Object object = createObject();
	componentManager->copyComponents(object, source);

	return object;
}

template<size_t SIZE>
template<typename T>
void ObjectManager<SIZE>::registerComponent()
{
	componentManager->newComponentPool<T>();
}

template<size_t SIZE>
template<typename T>
T& ObjectManager<SIZE>::addComponent(Object object)
{
	ComponentPool<T, SIZE>& pool = componentManager->getComponentPool<T>();
	pool.enableComponent(object);

	if (entityManager->isEntityMarked(object))
	{
		pool.markComponent(object);
	}

	return pool.getComponent(object);
}

template<size_t SIZE>
template<typename T>
T& ObjectManager<SIZE>::getComponent(Object object)
{
	ComponentPool<T, SIZE>& pool = componentManager->getComponentPool<T>();
	return pool.getComponent(object);
}

template<size_t SIZE>
template<typename T>
bool ObjectManager<SIZE>::hasComponent(Object object)
{
	ComponentPool<T, SIZE>& pool = componentManager->getComponentPool<T>();
	return pool.isComponentActive(object);
}

template<size_t SIZE>
template<typename T>
void ObjectManager<SIZE>::removeComponent(Object object)
{
	ComponentPool<T, SIZE>& pool = componentManager->getComponentPool<T>();
	pool.enableComponent(object);
}

template<size_t SIZE>
template<typename T>
void ObjectManager<SIZE>::copyComponent(Object destination, Object source)
{
	ComponentPool<T, SIZE>& pool = componentManager->getComponentPool<T>();
	pool.copyComponent(destination, source);
}

template<size_t SIZE>
template<typename T>
std::vector<T>& ObjectManager<SIZE>::getComponents()
{
	ComponentPool<T, SIZE>& pool = componentManager->getComponentPool<T>();
	return pool.getComponents();
}

template<size_t SIZE>
template<typename T>
ComponentPool<T, SIZE>& ObjectManager<SIZE>::getComponentPool()
{
	return componentManager->getComponentPool<T>();
}

template<size_t SIZE>
std::vector<size_t> const& ObjectManager<SIZE>::getAllActiveIndexes() const
{
	return entityManager->getAllActiveIndexes();
}

template<size_t SIZE>
void ObjectManager<SIZE>::reset()
{
	entityManager->reset();
	componentManager->reset();
	entityManager.release();
	componentManager.release();
}

#endif __OBJECT_MANAGER__