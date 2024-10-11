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
    : totalAllocation(0), componentPoolSize_(defaultSize), componentPools_()
{

}

bool Engine::ComponentManager::IsComponentRegistered(std::string const& componentName)
{
    for (std::string const& registeredName : componentTypeNames_)
    {
        if (registeredName == componentName)
        {
            return true;
        }
    }

    return false;
}

void Engine::ComponentManager::CopyAllComponentsAtIndex(size_t destination, size_t source)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second->CopyObject(destination, source);
    }
}

void Engine::ComponentManager::MarkAllComponentsAtIndex(size_t index)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second->MarkObject(index);
    }
}

void Engine::ComponentManager::RemoveAllComponentsAtIndex(size_t index)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        if (componentPool.second->IsObjectActive(index) == true)
        {
            componentPool.second->DestroyObject(index);
        }
    }
}

void Engine::ComponentManager::ResizePools(size_t newSize)
{
    totalAllocation *= newSize / componentPoolSize_;
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second->ResizePool(newSize);
    }
    componentPoolSize_ = newSize;
}

std::string const& Engine::ComponentManager::GetComponentName(std::type_index typeIndex) const
{
    for (size_t i = 0; i < componentPools_.size(); ++i) 
    {
        if (componentPools_[i].first == typeIndex) 
        {
            return componentTypeNames_[i];
        }
    }

    THROW_ERROR("Component of type " + std::string(typeIndex.name()) + " not registered.");
}

std::vector<std::string> const& Engine::ComponentManager::GetComponentTypeNames()
{
    return componentTypeNames_;
}

size_t Engine::ComponentManager::GetComponentPoolSize()
{
    return componentPoolSize_;
}

void Engine::ComponentManager::Reset()
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second->Reset();
    }
}

void Engine::ComponentManager::Clear()
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second.reset();
    }

    totalAllocation = 0;
    componentPools_.clear();
    componentTypeNames_.clear();
}

size_t Engine::ComponentManager::GetTotalAllocation()
{
    return totalAllocation;
}