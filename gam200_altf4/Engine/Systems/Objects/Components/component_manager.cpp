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

void Engine::ComponentManager::CopyAllComponentsAtIndex(size_t destination, size_t source)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        ObjectPool<Component>& poolReference = *static_cast<ObjectPool<Component>*>(componentPool.second.get());

        if (poolReference.IsObjectActive(source) == true)
        {           
            poolReference.CreateObjectAtIndex(destination);
        }

        poolReference.GetObjectReference(destination) = poolReference.GetObjectReference(source);
    }
}

void Engine::ComponentManager::MarkAllComponentsAtIndex(size_t index)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->MarkObject(index);
    }
}

void Engine::ComponentManager::RemoveAllComponentsAtIndex(size_t index)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->DestroyObject(index);
    }
}

void Engine::ComponentManager::ResizePools(size_t newSize)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->ResizePool(newSize);
    }
}

size_t Engine::ComponentManager::GetComponentPoolSize()
{
    return componentPoolSize_;
}

std::vector<std::type_index> const& Engine::ComponentManager::GetComponentTypes() const
{
    return componentTypes_;
}

void Engine::ComponentManager::Reset()
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        static_cast<ObjectPool<Component>*>(componentPool.second.get())->Reset();
    }
}

void Engine::ComponentManager::Clear()
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second.reset();
    }

    componentPools_.clear();
    componentTypes_.clear();
}