/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       pool.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations and definitions for the pbject pool class
            template. The object pool class is a container that initialise a set of objects 
            rather than allocating and destroying them. This file also implements a pool
            base class that object pool inherits from to allow different types of object
            pool to be stored under the same vector using a unique pointer.
\log        11/09/24 - Created file
            12/09/24 - Create a pool base class for type erasure
*/
//========================================================================================//

// Header Guard
#ifndef __POOL__ 
#define __POOL__

//===================//
//  DEFINES
//===================//

#define TRUE 1
#define FALSE 0

//===================//
//  DECLARATIONS
//===================//

// Base class that Object Pool inherits from to allow different types of Object Pool to be 
// stored under the same vector using a unique pointer.
class Pool
{
    public:
        // Default constructor for Pool class.
        Pool() = default;

        // Virtual destructor for Pool class.
        virtual ~Pool() = default;

        // Deleted pool copy operator.
        Pool(Pool const&) = delete;

        // Deleted pool copy assignment operator.
        Pool& operator=(Pool const&) = delete;
        
        // Pure virtual functions for a pool template.
        // Refer to ObjectPool for documentation with regards to these functions
        virtual std::type_index const& GetType() = 0;
        virtual std::string const& GetTypeName() = 0;
        virtual size_t CreateObject() = 0;
        virtual bool IsObjectActive(size_t index) = 0;
        virtual void MarkObject(size_t) = 0;
        virtual void DestroyObject(size_t) = 0;
        virtual size_t GetPoolSize() const = 0;
        virtual void* GetObjectPointer(size_t) = 0;
        virtual void CreateObjectAtIndex(size_t) = 0;
        virtual void CopyObject(size_t, size_t) = 0;
        virtual bool ResizePool(size_t) = 0;
        virtual void Reset() = 0;
        virtual void Clear() = 0;
};

// A class that contains a vector of set objects that can be reused rather than allocating 
// and destroying them.
template<typename T>
class ObjectPool : public Pool
{
    public:
        // Parameterised constructor for the object pool class to set a default size for the
        // vector.
        ObjectPool(std::string const& objectName, size_t defaultSize);

        // Destructor for object pool class.
        ~ObjectPool();

        // Get the type of object stored in the pool.
        std::type_index const& GetType() override;

        // Get the name of object stored in the pool.
        std::string const& GetTypeName() override;

        // Creates a new object and returns its index.
        size_t CreateObject() override;
        
        // Returns true if the object at the given index is active.
        bool IsObjectActive(size_t index) override;

        // Returns a reference to the object at the given index.
        T& GetObjectReference(size_t index);

        // Returns the size of the object pool.
        size_t GetPoolSize() const override;

        // Returns a const reference to all active object indexes.
        std::vector<size_t> const& GetAllActiveObjectIndexes() const;

        // Marks an object at specified index. Marked objects will remain in the pool but will 
        // not be considered active for updates in the system.
        void MarkObject(size_t index) override;
        
        // Destroys an object at the given index.
        void DestroyObject(size_t index) override;

        // Returns a raw pointer to the object.
        void* GetObjectPointer(size_t index) override;

        // Creates a object at specified index.
        void CreateObjectAtIndex(size_t index) override;

        // Copy object from a source to a destination.
        void CopyObject(size_t destination, size_t source) override;

        // Resizes the object pool to the specified new size and returns true if successful.
        bool ResizePool(size_t newSize) override;

        // Move data to pool at index
        void MoveObject(size_t index, T&& data);

        // Resets the value of all objects.
        void Reset() override;

        // Clears all objects from the pool.
        void Clear() override;

    private:
        // Name of the object in the pool.
        std::string const objectName_;

        // Type index of the object in the pool.
        std::type_index objectTypeIndex_;

        // The vector containing a defined number of objects.
        std::vector<T> poolObjects_;

        // The vector containing statuses of each object pool.
        std::vector<char> poolObjectStatus_;

        // The vector containing active object pool via its index
        std::vector<size_t> activePoolIndexes_;
};

//===================//
//  DEFINITIONS
//===================//

template<typename T>
ObjectPool<T>::ObjectPool(std::string const& objectName, size_t defaultSize)
    : objectName_(objectName), objectTypeIndex_(std::type_index(typeid(*this))), 
    poolObjects_(defaultSize), poolObjectStatus_(defaultSize, FALSE), activePoolIndexes_()
{
    activePoolIndexes_.reserve(defaultSize);
}

template<typename T>
ObjectPool<T>::~ObjectPool()
{
    Clear();
}

template<typename T>
std::type_index const& ObjectPool<T>::GetType()
{
    return objectTypeIndex_;
}

template<typename T>
std::string const& ObjectPool<T>::GetTypeName()
{
    return objectName_;
}

template<typename T>
size_t ObjectPool<T>::CreateObject()
{
    for (size_t x = 0; x < poolObjectStatus_.size(); ++x)
    {
        if (poolObjectStatus_[x] == FALSE)
        {
            poolObjects_[x] = T();
            poolObjectStatus_[x] = TRUE;          
            auto it = std::find(activePoolIndexes_.begin(), activePoolIndexes_.end(), x);
            if (it == activePoolIndexes_.end())
            {
                activePoolIndexes_.push_back(x);
            }
            return x;
        }
    }

    THROW_ERROR("No available Objects left in the pool.");
}

template<typename T>
bool ObjectPool<T>::IsObjectActive(size_t index)
{
    return poolObjectStatus_[index];
}

template<typename T>
T& ObjectPool<T>::GetObjectReference(size_t index)
{
    if (index >= poolObjectStatus_.size())
    {
        THROW_ERROR("Index is out of bounds.");
    }

    if (poolObjectStatus_[index] == false)
    {
        Window::Console::LogV("WARNING! Attempted to reference an inactive object! ID:", index, "Type:", typeid(T).name());
    }

    return poolObjects_[index];
}

template<typename T>
size_t ObjectPool<T>::GetPoolSize() const
{
    return poolObjects_.size();
}

template<typename T>
std::vector<size_t> const& ObjectPool<T>::GetAllActiveObjectIndexes() const
{
    return activePoolIndexes_;
}

template<typename T>
void ObjectPool<T>::MarkObject(size_t index)
{
    std::vector<size_t>::iterator it = std::find(activePoolIndexes_.begin(), activePoolIndexes_.end(), index);

    if (it != activePoolIndexes_.end())
    {
        activePoolIndexes_.erase(it);
    }
}

template<typename T>
void ObjectPool<T>::DestroyObject(size_t index)
{
    if (index >= poolObjectStatus_.size())
    {
        THROW_ERROR("Index is out of bounds.");
    }

    if (poolObjectStatus_[index] == false)
    {
        THROW_ERROR("Attempted to destroy an inactive Object.");
    }

    std::vector<size_t>::iterator it = std::find(activePoolIndexes_.begin(), activePoolIndexes_.end(), index);

    if (it != activePoolIndexes_.end())
    {
        activePoolIndexes_.erase(it);
    }

    poolObjectStatus_[index] = false;
}

template<typename T>
void* ObjectPool<T>::GetObjectPointer(size_t index)
{
    return &poolObjects_[index];
}

template<typename T>
void ObjectPool<T>::CreateObjectAtIndex(size_t index)
{
    if (poolObjectStatus_[index] == TRUE)
    {
        THROW_ERROR("Object is already assigned.");
    }

    poolObjects_[index] = std::move(T());
    poolObjectStatus_[index] = TRUE;
    activePoolIndexes_.push_back(index);
}

template<typename T>
void ObjectPool<T>::CopyObject(size_t destination, size_t source)
{
    poolObjects_[destination] = poolObjects_[source];
    poolObjectStatus_[destination] = poolObjectStatus_[source];

    if (poolObjectStatus_[destination] == TRUE)
    {
        auto it = std::find(activePoolIndexes_.begin(), activePoolIndexes_.end(), destination);
        if (it == activePoolIndexes_.end())
        {
            activePoolIndexes_.push_back(destination);
        }
    }
}

template<typename T>
bool ObjectPool<T>::ResizePool(size_t newSize)
{
    if (poolObjects_.size() >= newSize)
    {
        return false;
    }

    poolObjects_.resize(newSize);
    poolObjectStatus_.resize(newSize);
    activePoolIndexes_.reserve(newSize);

    return true;
}

template<typename T>
void ObjectPool<T>::MoveObject(size_t index, T&& data)
{
    poolObjects_[index] = std::move(data);
}

template<typename T>
void ObjectPool<T>::Reset()
{
    for (size_t x = 0; x < poolObjects_.size(); ++x)
    {
        poolObjects_[x] = std::move(T());
        poolObjectStatus_[x] = false;
    }

    activePoolIndexes_.clear();
}

template<typename T>
void ObjectPool<T>::Clear()
{
    poolObjects_.clear();
    poolObjectStatus_.clear();
    activePoolIndexes_.clear();
}

#endif// __POOL__