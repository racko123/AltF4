/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       component_pool.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations...
\log        10/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COMPONENT_POOL__ 
#define __COMPONENT_POOL__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../pch.hpp"

//===================//
//  DECLARATIONS
//===================//

template<typename T, size_t SIZE>
class ComponentPool : public Pool<SIZE>
{
    public:
        ComponentPool();

        void enableComponent(size_t index);
        void disableComponent(size_t index);
        T& getComponent(size_t index);
        bool isComponentActive(size_t index);
        void markComponent(size_t index);
        void copyComponent(size_t destination, size_t source);
        void deleteAllMarkedComponents();
        std::vector<T>& getAllComponents();
        std::vector<size_t> const& getAllActiveIndexes() const;
        void resetPool();

    protected:
        virtual void mark(size_t index) override;
        virtual void copy(size_t destination, size_t source) override;
        virtual void set(size_t index, bool active) override;

        std::vector<T> components;
        std::vector<size_t> markedIndexes;
        std::vector<size_t> activeIndexes;
};

//===================//
//  DEFINITIONS
//===================//

template<typename T, size_t SIZE>
ComponentPool<T, SIZE>::ComponentPool() :
    Pool<SIZE>(), components(SIZE), activeIndexes()
{

}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::enableComponent(size_t index)
{
    if (index >= this->pool.size())
    {
        THROW_ERROR("Index out of bounds");
    }

    components[index] = T();
    this->pool[index] = true;
    activeIndexes.push_back(index);
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::disableComponent(size_t index)
{
    if (index >= this->pool.size())
    {
        THROW_ERROR("Index out of bounds for component pool.");
    }

    this->pool[index] = false;

    std::vector<size_t>::iterator it = std::find(activeIndexes.begin(), activeIndexes.end(), index);
    if (it != activeIndexes.end())
    {
        activeIndexes.erase(it);
    }
}

template<typename T, size_t SIZE>
T& ComponentPool<T, SIZE>::getComponent(size_t index)
{
    if (index >= this->pool.size())
    {
        THROW_ERROR("Index out of bounds");
    }

    return components[index];
}

template<typename T, size_t SIZE>
bool ComponentPool<T, SIZE>::isComponentActive(size_t index)
{
    if (index >= this->pool.size())
    {
        THROW_ERROR("Index out of bounds for component pool");
    }

    return this->pool[index];
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::markComponent(size_t index)
{
    mark(index);
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::copyComponent(size_t destination, size_t source)
{
    copy(destination, source);
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::deleteAllMarkedComponents()
{
    for (size_t index : markedIndexes)
    {
        this->pool[index] = false;
    }

    markedIndexes.clear();
}

template<typename T, size_t SIZE>
std::vector<T>& ComponentPool<T, SIZE>::getAllComponents()
{
    return components;
}

template<typename T, size_t SIZE>
std::vector<size_t> const& ComponentPool<T, SIZE>::getAllActiveIndexes() const
{
    return activeIndexes;
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::resetPool()
{
    this->pool.reset();
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::mark(size_t index)
{
    if (isComponentActive(index) == true)
    {
        std::vector<size_t>::iterator it = std::find(activeIndexes.begin(), activeIndexes.end(), index);
        if (it != activeIndexes.end())
        {
            activeIndexes.erase(it);
        }
    }

    markedIndexes.push_back(index);
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::copy(size_t destination, size_t source)
{
    if (isComponentActive(source) == true)
    {
        enableComponent(destination);
        components[destination] = components[source];
    }
    else
    {
        disableComponent(destination);
    }
}

template<typename T, size_t SIZE>
void ComponentPool<T, SIZE>::set(size_t index, bool active)
{
    if (active == true)
    {
        enableComponent(index);
    }
    else
    {
        disableComponent(index);
    }
}

#endif __COMPONENT_POOL__