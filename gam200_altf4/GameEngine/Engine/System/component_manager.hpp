/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       component_manager.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations...
\log        10/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COMPONENT_MANAGER__ 
#define __COMPONENT_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../pch.hpp"

// Component pool templates
#include "component_pool.hpp"

//===================//
//  DECLARATIONS
//===================//
template<size_t SIZE>
class ComponentManager
{
    public:
        ComponentManager();

        template<typename T>
        void newComponentPool();

        template<typename T>
        ComponentPool<T, SIZE>& getComponentPool();

        std::vector<std::type_index> const& getComponentTypes() const;

        void markComponentsOfIndex(size_t index);
        void disableAllComponentsOfIndex(size_t index);
        void copyComponents(size_t destination, size_t source);
        void reset();

    protected:
        std::vector<std::type_index> types;
        std::unordered_map<std::type_index, std::unique_ptr<Pool<SIZE>>> componentPools;
};

//===================//
//  DEFINITIONS
//===================//

template<size_t SIZE>
ComponentManager<SIZE>::ComponentManager()
    : types(), componentPools()
{

}

template<size_t SIZE>
template<typename T>
void ComponentManager<SIZE>::newComponentPool()
{
    std::type_index typeIndex = std::type_index(typeid(T));

    if (componentPools.find(typeIndex) != componentPools.end())
    {
        THROW_ERROR("Component pools already contain a pool of the referenced type");
    }

    types.push_back(typeIndex);
    componentPools[typeIndex] = std::make_unique<ComponentPool<T, SIZE>>();
}

template<size_t SIZE>
template<typename T>
ComponentPool<T, SIZE>& ComponentManager<SIZE>::getComponentPool()
{
    std::type_index typeIndex = std::type_index(typeid(T));

    if (componentPools.find(typeIndex) == componentPools.end())
    {
        THROW_ERROR("Component pools does not contain a pool of the referenced type");
    }

    return *static_cast<ComponentPool<T, SIZE>*>(componentPools[typeIndex].get());
}

template<size_t SIZE>
std::vector<std::type_index> const& ComponentManager<SIZE>::getComponentTypes() const
{
    return types;
}

template<size_t SIZE>
void ComponentManager<SIZE>::markComponentsOfIndex(size_t index)
{
    for (auto it = componentPools.begin(); it != componentPools.end(); ++it)
    {
        it->second.get()->mark(index);
    }
}

template<size_t SIZE>
void ComponentManager<SIZE>::disableAllComponentsOfIndex(size_t index)
{
    for (auto it = componentPools.begin(); it != componentPools.end(); ++it)
    {
        it->second.get()->set(index, false);
    }
}

template<size_t SIZE>
void ComponentManager<SIZE>::copyComponents(size_t destination, size_t source)
{
    for (auto it = componentPools.begin(); it != componentPools.end(); ++it)
    {
        it->second.get()->copy(destination, source);
    }
}

template<size_t SIZE>
void ComponentManager<SIZE>::reset()
{
    componentPools.clear();
}

#endif __COMPONENT_MANAGER__