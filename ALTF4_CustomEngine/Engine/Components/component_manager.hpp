/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       component_manager.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations for the ComponentManager class which manages 
            component pools for different types of components in the entity-component 
            system architecture.
\log        11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COMPONENT_MANAGER__ 
#define __COMPONENT_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Provides the common interface for all components
#include "component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
    // This class registers and manages component pools for different component types.
    class ComponentManager
    {
        public:
            // Parameterised constructor for component manager with default size for pools.
            ComponentManager(size_t defaultSize = 1024);

            // Registers a new component via its type index and name.
            template<typename T>
            void RegisterComponent(std::string const& componentName);

            // Returns a reference to the pool of components via its type index.
            template<typename T>
            ObjectPool<T>& GetComponentPool();

            // Returns true if component is already registered.
            bool IsComponentRegistered(std::string const& componentName);

            // Copy a specific component in the pool from the source index to the destination index
            template<typename T>
            void CopySpecificComponentAtIndex(size_t destination, size_t source);

            // Copy all components from pools from the source index to the destination index
            void CopyAllComponentsAtIndex(size_t destination, size_t source);

            // Mark all components from pools of a specific index. Marked components will remain 
            // in the pool but will not be considered active for updates in the system.
            void MarkAllComponentsAtIndex(size_t index);

            // Remove all components from pools of a specific index.
            void RemoveAllComponentsAtIndex(size_t index);

            // Resizes all component pools to the specified new size.
            void ResizePools(size_t newSize);

            // Updates all active components of the specified type with the function.
            template<typename T, typename Function>
            void UpdateComponents(Function&& function);

            // Updates all active components of the 2 specified types with the function.
            template<typename T, typename U, typename Function>
            void UpdateComponents(Function&& function);

            // Get the name of component from its type index
            std::string const& GetComponentName(std::type_index typeIndex) const;

            // Get all the names of components registered in the system.
            std::vector<std::string> const& GetComponentTypeNames();

            // Return the size of the component pools.
            size_t GetComponentPoolSize();

            // Resets all values of registered components.
            void Reset();

            // Clears all registered components.
            void Clear();

            // Returns the total size of component pools allocated
            size_t GetTotalAllocation();

        protected:
            // Total allocations
            size_t totalAllocation;

            // The size of the component pools.
            size_t componentPoolSize_;

            // Stores the names of components registered
            std::vector<std::string> componentTypeNames_;

            // Stores the pool of components mapped by their type index.
            std::vector<std::pair<std::type_index, std::unique_ptr<Pool>>> componentPools_;
    };
}
//===================//
//  DEFINITIONS
//===================//

template<typename T>
void Engine::ComponentManager::RegisterComponent(std::string const& componentName)
{
    static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");

    std::type_index typeIndex = std::type_index(typeid(T));

    for (std::pair<std::type_index, std::unique_ptr<Pool>> const& componentPool : componentPools_)
    {
        if (componentPool.first == typeIndex)
        {
            THROW_ERROR("Referenced component " + componentName + " is already registered.");
        }
    }

    componentTypeNames_.push_back(componentName);
    componentPools_.emplace_back(typeIndex, 
        std::make_unique<ObjectPool<T>>(componentName, componentPoolSize_));
    size_t allocated = sizeof(T) * componentPoolSize_;
    totalAllocation += allocated;
    std::ostringstream sstream;
    float allocatedKB = allocated / 1024.0f;
    sstream << "Allocated Data for " << componentName << ": "
        << std::fixed << std::setprecision(2) << allocatedKB << " KB";
    Window::Console::Log(sstream.str());
}

template<typename T>
ObjectPool<T>& Engine::ComponentManager::GetComponentPool()
{
    static_assert(std::is_base_of<Component, T>::value, "T must be derived from Component");

    std::type_index typeIndex = std::type_index(typeid(T));

    for (std::pair<std::type_index, std::unique_ptr<Pool>> const& componentPool : componentPools_)
    {
        if (componentPool.first == typeIndex)
        {
            return *static_cast<ObjectPool<T>*>(componentPool.second.get());
        }
    }

    THROW_ERROR("Referenced component " + std::string(typeIndex.name()) + " is not registered.");
}

template<typename T>
void Engine::ComponentManager::CopySpecificComponentAtIndex(size_t destination, size_t source)
{
    ObjectPool<T>& componentPool = GetComponentPool<T>();
    componentPool.CopyObject(destination, source);
}

template<typename T, typename Function>
void Engine::ComponentManager::UpdateComponents(Function&& function)
{
    ObjectPool<T>& pool = GetComponentPool<T>();

    for (size_t index : pool.GetAllActiveObjectIndexes())
    {
        function(pool.GetObjectReference(index));
    }
}

template<typename T, typename U, typename Function>
void Engine::ComponentManager::UpdateComponents(Function&& function)
{
    ObjectPool<T>& tPool = GetComponentPool<T>();
    ObjectPool<U>& uPool = GetComponentPool<U>();

    for (size_t index : tPool.GetAllActiveObjectIndexes())
    {
        if (uPool.IsObjectActive(index))
        {
            function(tPool.GetObjectReference(index), uPool.GetObjectReference(index));
        }
    }
}

#endif// __COMPONENT_MANAGER__