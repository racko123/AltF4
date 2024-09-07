/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       singleton.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations and definitions for a singleton template for 
            ensuring that only one instance of a class exists throughout the application 
            lifetime.
\log        07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __SINGLETON__ 
#define __SINGLETON__

//===================//
//  DECLARATIONS
//===================//

/**********************************************************************************/
/*!
\brief
    A template class for creating Singleton objects.
*/
/**********************************************************************************/
template <typename T>
class Singleton
{
    public:
        /**********************************************************************************/
        /*!
        \brief 
            Provides global access to the singleton instance of the class.

        \return T&
            A reference to the single instance of the class `T`.
        */
        /**********************************************************************************/
        static T& getInstance();

        Singleton() = default;
        ~Singleton() = default;

    private:
        Singleton(Singleton const&) = delete;
        Singleton& operator=(Singleton const&) = delete;
        Singleton(Singleton&&) = delete;
        Singleton& operator=(Singleton&&) = delete;
};

//===================//
//  DEFINITIONS
//===================//

template<typename T>
T& Singleton<T>::getInstance()
{
    static T instance;
    return instance;
}

#endif __TEMPLATES__