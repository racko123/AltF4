/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision_component.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains definitions for Collision Component class that handles all
            the collision data.
\log        20/09/24 - Created file
            27/09/24 - Improved naming conventions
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
    CollisionComponent::CollisionComponent()
        : collisionType_(CollisionType::None), position_(0, 0), size_(0, 0), scale_(1, 1), isColliding_(false) {}

    // Parameterized constructor
    CollisionComponent::CollisionComponent(CollisionType type_)
        : collisionType_(type_), position_(0, 0), size_(0, 0), scale_(1, 1), isColliding_(false) {}

    // Create collider type for object
    void CollisionComponent::CreateCollider(CollisionType type) { collisionType_ = type; }

    // Serialize collision component data
    std::string CollisionComponent::Serialize()
    {
        return "";
    }

    // Deserialize data to update the component state
    void CollisionComponent::Deserialize(std::string const& data_)
    {
        UNREFERENCED_PARAMETER(data_);
    }

    // Getters and Setters
    CollisionType CollisionComponent::GetCollisionType() const { return collisionType_; }
    void CollisionComponent::SetCollisionType(CollisionType type_) { collisionType_ = type_; }

    Vector2D CollisionComponent::GetPosition() const { return position_; }
    void CollisionComponent::SetPosition(Vector2D position_) { position_ = position_; }

    Vector2D CollisionComponent::GetSize() const { return size_; }
    void CollisionComponent::SetSize(Vector2D size_) { size_ = size_; }

    Vector2D CollisionComponent::GetScale() const { return scale_; }
    void CollisionComponent::SetScale(Vector2D scale_) { scale_ = scale_; }

    bool CollisionComponent::IsColliding() const { return isColliding_; }
    void CollisionComponent::SetColliding(bool isColliding) { isColliding_ = isColliding; }

    // Create Axis Aligned Bounding Box (AABB) collision for the object
    AABB CollisionComponent::CreateAABB(const Vector2D& position) const
    {
        Vector2D minPoint = position;
        Vector2D maxPoint = { position.x + size_.x * scale_.x, position.y + size_.y * scale_.y };
        return AABB(minPoint, maxPoint);
    }

    // Set a new Axis Aligned Bounding Box for the object
    void CollisionComponent::SetNewAABB(const AABB& aabb)
    {
        position_ = aabb.GetMin();
        size_ = { aabb.GetWidth(), aabb.GetHeight() };
    }
}