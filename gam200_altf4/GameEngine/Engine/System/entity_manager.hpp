/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       entity_manager.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations...
\log        10/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __ENTITY_MANAGER__
#define __ENTITY_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../pch.hpp"

//===================//
//  DECLARATIONS
//===================//

template<size_t SIZE>
class EntityManager : protected Pool<SIZE>
{
    public:
        EntityManager();
        size_t newEntity();
        bool isEntityActive(size_t index);
        void deleteEntity(size_t index);
        void markEntity(size_t index);
        bool isEntityMarked(size_t index);
        void deleteMarkedEntities();
        std::vector<size_t> const& getAllActiveIndexes() const;

        void reset();

    protected:
        size_t marker;
        std::vector<size_t> activeIndexes;
        std::vector<size_t> markedIndexes;
};

//===================//
//  DEFINITIONS
//===================//

template<size_t SIZE>
EntityManager<SIZE>::EntityManager() : Pool<SIZE>(), marker(0), activeIndexes()
{

}

template<size_t SIZE>
size_t EntityManager<SIZE>::newEntity()
{
    for (size_t x = marker; x < SIZE; ++x)
    {
        if (this->pool[x] == false)
        {
            this->pool[x] = true;
            activeIndexes.push_back(x);
            marker = x + 1;
            return x;
        }
    }

    THROW_ERROR("Maximum number of entities allocated from entity pool");
}

template<size_t SIZE>
bool EntityManager<SIZE>::isEntityActive(size_t index)
{
    return this->pool[index];
}

template<size_t SIZE>
std::vector<size_t> const& EntityManager<SIZE>::getAllActiveIndexes() const
{
    return activeIndexes;
}

template<size_t SIZE>
void EntityManager<SIZE>::deleteEntity(size_t index)
{
    this->pool[index] = false;
    marker = index;

    std::vector<size_t>::iterator it = std::find(activeIndexes.begin(), activeIndexes.end(), index);
    if (it != activeIndexes.end())
    {
        activeIndexes.erase(it);
    }
}

template<size_t SIZE>
void EntityManager<SIZE>::markEntity(size_t index)
{
    if (isEntityActive(index) == true)
    {
        std::vector<size_t>::iterator it = std::find(activeIndexes.begin(), activeIndexes.end(), index);
        if (it != activeIndexes.end())
        {
            activeIndexes.erase(it);
        }
    }

    markedIndexes.push_back(index);
}

template<size_t SIZE>
bool EntityManager<SIZE>::isEntityMarked(size_t index)
{
    return std::find(markedIndexes.begin(), markedIndexes.end(), index) != markedIndexes.end();
}

template<size_t SIZE>
void EntityManager<SIZE>::deleteMarkedEntities()
{
    for (size_t index : markedIndexes)
    {
        this->pool[index] = false;
        marker = index;
    }

    markedIndexes.clear();
}

template<size_t SIZE>
void EntityManager<SIZE>::reset()
{
    marker = 0;
    activeIndexes.clear();
    markedIndexes.clear();
    this->pool.reset();
}

#endif __ENTITY_MANAGER__