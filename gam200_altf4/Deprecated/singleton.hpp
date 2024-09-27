////////////////////////////////////////////////////////////////////////////////////////////
// DEPRECATED                                                                             //
// CHANGED TO DEPENDENCY INJECTION APPROACH                                               //
////////////////////////////////////////////////////////////////////////////////////////////

/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       singleton.hpp
*/
//========================================================================================//

// Header Guard
#ifndef __SINGLETON__ 
#define __SINGLETON__

//===================//
//  DECLARATIONS
//===================//

// A class template to provide a single global access to an instance of the class.
template <typename T>
class Singleton
{
    public:
        // Returns an instance of the singleton class.
        static T& GetInstance();
        
        // Default constructor for the singleton class.
        Singleton() = default;

        // Default destructor for the singleton class.
        ~Singleton() = default;

    private:
        // Deleted copy contructor for the singleton class.
        Singleton(Singleton const&) = delete;

        // Deleted copy assignment constructor for the singleton class.
        Singleton& operator=(Singleton const&) = delete;

        // Deleted move constructor for the singleton class.
        Singleton(Singleton&&) = delete;

        // Deleted copy assignment constructor for the singleton class.
        Singleton& operator=(Singleton&&) = delete;
};

//===================//
//  DEFINITIONS
//===================//

template<typename T>
T& Singleton<T>::GetInstance()
{
    static T instance;
    return instance;
}

#endif __SINGLETON__