/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision_component.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains definitions for Collision Component class that handles all
            the collision data.
\log        20/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "collision_component.hpp"

//===================//
//  DEFINITIONS
//===================//

namespace Engine
{
    // Default constructor
    CollisionComponent::CollisionComponent() :
        collisionType_(CollisionType::None), size_(), isTriggered_(false) {}

    // Parameterized constructor
    CollisionComponent::CollisionComponent(CollisionType type) :
        collisionType_(type), size_(), isTriggered_(false)
    {
        CreateCollider(type);
    }

    // Explicit Parameterized constructor
    void CollisionComponent::CreateCollider(CollisionType type)
    {
        collisionType_ = type;

        switch (type)
        {
        case CollisionType::Rectangle:
            size_ = Vector2D(1.0f, 1.0f);   // Default size
            break;

        case CollisionType::Circle:
            size_ = Vector2D(0.5f, 0.0f);   // Default radius (x component is radius)
            break;

        case CollisionType::None:           // None

        default:
            THROW_ERROR("No collision type found.");
            break;

        }
    }

    CollisionType CollisionComponent::GetCollisionType() const { return collisionType_; }
    void CollisionComponent::SetCollisionType(CollisionType type) { collisionType_ = type; }

    Vector2D CollisionComponent::GetSize() const { return size_; }
    void CollisionComponent::SetSize(Vector2D size) { size_ = size; }

    bool CollisionComponent::IsTriggered() const { return isTriggered_; }
    void CollisionComponent::SetTriggered(bool isTriggered) { isTriggered_ = isTriggered; }

    AABB CollisionComponent::GetAABB(const Vector2D& position) const
    {
        Vector2D half_ = size_ * 0.5f;

        Vector2D min_ = position - half_;
        Vector2D max_ = position + half_;

        return AABB(min_, max_);
    }

    void CollisionComponent::SetAABB(const AABB& aabb)
    {
        Vector2D newSize_ = aabb.GetMax() - aabb.GetMin();
        size_ = newSize_;
    }

}