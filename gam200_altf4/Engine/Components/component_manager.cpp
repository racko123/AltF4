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

bool Engine::ComponentManager::SerialiseComponent(size_t index, std::string const& componentName, std::string& componentData)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        if (componentPool.second->GetTypeName() == componentName)
        {
            // Only serialise active components
            if (componentPool.second->IsObjectActive(index) == true)
            {
                void* object = componentPool.second->GetObjectPointer(index);
                componentData = static_cast<Component*>(object)->Serialize();
                return true;
            }
            else
            {
                return false;
            }
        }
    }

    THROW_ERROR("Attempted to serialise an unregistered component of type " + componentName);
}

void Engine::ComponentManager::DeserialiseComponent(size_t index, std::string const& componentName,
    std::string const& componentData)
{
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        if (componentPool.second->GetTypeName() == componentName)
        {
            void* object = componentPool.second->GetObjectPointer(index);
            if (componentPool.second->IsObjectActive(index) == false)
            {
                componentPool.second->CreateObjectAtIndex(index);
            }
            static_cast<Component*>(object)->Deserialize(componentData);
            return;
        }
    }

    THROW_ERROR("Attempted to deserialise an unregistered component of type " + componentName);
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
    for (std::pair<std::type_index, std::unique_ptr<Pool>>& componentPool : componentPools_)
    {
        componentPool.second->ResizePool(newSize);
    }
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

    componentPools_.clear();
    componentTypeNames_.clear();
}