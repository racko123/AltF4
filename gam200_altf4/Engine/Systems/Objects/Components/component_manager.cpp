/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       component_manager.cpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains definitions for the ComponentManager class which manages 
            component pools for different types of components in the entity-component 
            system architecture.
\log        11/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "component_manager.hpp"

//===================//
//  DEFINITIONS
//===================//

Engine::ComponentManager::ComponentManager(size_t defaultSize)
    : componentPoolSize_(defaultSize), componentPools_()
{

}

void Engine::ComponentManager::copyAllComponentsOfIndex(size_t destination, size_t source)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        ObjectPool<Component>& poolReference = *static_cast<ObjectPool<Component>*>(componentPool.second.get());

        if (poolReference.isObjectActive(source) == true)
        {           
            poolReference.createObjectAtIndex(destination);
        }

        poolReference.getObject(destination) = poolReference.getObject(source);
    }
}

void Engine::ComponentManager::markAllComponentsOfIndex(size_t index)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->markObject(index);
    }
}

void Engine::ComponentManager::removeAllComponentsOfIndex(size_t index)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->destroyObject(index);
    }
}

void Engine::ComponentManager::resizePools(size_t newSize)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->resizePool(newSize);
    }
}

size_t Engine::ComponentManager::getComponentPoolSize()
{
    return componentPoolSize_;
}

std::vector<std::type_index> const& Engine::ComponentManager::getComponentTypes() const
{
    return componentTypes_;
}

void Engine::ComponentManager::reset()
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->reset();
    }
}

void Engine::ComponentManager::clear()
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second.reset();
    }

    componentPools_.clear();
    componentTypes_.clear();
}