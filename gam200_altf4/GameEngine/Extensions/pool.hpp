/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       pool.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations and definitions for the Pool class template. 
            The Pool class is a container that manages a fixed-size bitset, allowing
            for activation and deactivation of elements based on their index.
\log        07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __POOL__ 
#define __POOL__

//===================//
//  HEADERS
//===================//

// Provides the bitset class for managing a fixed-size sequence of bits, useful for 
// bit manipulation and storage
#include <bitset>

// Provides the vector class for dynamic array operations, allowing for resizing and 
// element access
#include <vector>

//===================//
//  DECLARATIONS
//===================//

/**********************************************************************************/
/*!
\brief
    A template class Pool that uses a fixed-size bitset to manage active/inactive
    states of its elements.
*/
/**********************************************************************************/
template<size_t SIZE>
class Pool
{
    public:
        /**********************************************************************************/
        /*!
        \brief
            Default constructor for Pool.
        */
        /**********************************************************************************/
        Pool();

        /**********************************************************************************/
        /*!
        \brief
            Virtual constructor for Pool.
        */
        /**********************************************************************************/
        virtual ~Pool() = default;

        /**********************************************************************************/
        /*!
        \brief      
            Set the state of an element in the pool.

        \param[in] index (size_t)
            The index of the element to set.

        \param[in] active (bool)
            The state to set the element to (true for active, false for inactive).
        */
        /**********************************************************************************/
        virtual void set(size_t index, bool active);

        /**********************************************************************************/
        /*!
        \brief
            Copies the state of a source element to a destination in the pool.

        \param[in] destination (size_t)
            The index of the element to set.

        \param[in] source (size_t)
            The index of the element to copy.
        */
        /**********************************************************************************/
        virtual void copy(size_t destination, size_t source);

        /**********************************************************************************/
        /*!
        \brief
            Marks an element, either for deletion or other functions.

        \param[in] index (size_t)
            The index of the element to mark.
        */
        /**********************************************************************************/
        virtual void mark(size_t index);

        /**********************************************************************************/
        /*!
        \brief
            Resets the states of all elements in the pool.
        */
        /**********************************************************************************/
        virtual void reset();

    protected:
        // bitset representing the states of elements in the pool
        std::bitset<SIZE> pool;

    private:
        // deleted copy, move, copy assignment and move assignment
        // to prevent copying and moving of any class that inherits this template
        Pool(Pool const&) = delete;
        Pool(Pool&&) = delete;
        Pool& operator=(Pool const&) = delete;
        Pool& operator=(Pool&&) = delete;
};

//===================//
//  DEFINITIONS
//===================//

template<size_t SIZE>
Pool<SIZE>::Pool()
    : pool()
{

}

template<size_t SIZE>
void Pool<SIZE>::set(size_t index, bool active)
{
    pool[index] = active;
}

template<size_t SIZE>
inline void Pool<SIZE>::copy(size_t destination, size_t source)
{
    pool[destination] = pool[source];
}

template<size_t SIZE>
void Pool<SIZE>::mark(size_t index)
{
    UNREFERENCED_PARAMETER(index);
}

template<size_t SIZE>
void Pool<SIZE>::reset()
{
    pool.reset();
}

#endif __POOL__