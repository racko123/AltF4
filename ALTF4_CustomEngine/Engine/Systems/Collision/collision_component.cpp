/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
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
    // Create collider type for object
    void CollisionComponent::CreateCollider(CollisionType type) { collisionType_ = type; }

    CollisionType CollisionComponent::GetCollisionType() const { return collisionType_; }
    void CollisionComponent::SetCollisionType(CollisionType type) { collisionType_ = type; }

    Vector2D CollisionComponent::GetPosition() const { return position_; }
    void CollisionComponent::SetPosition(Vector2D position) { position_ = position; }

    Vector2D CollisionComponent::GetSize() const { return size_; }
    void CollisionComponent::SetSize(Vector2D size) { size_ = size; }

    Vector2D CollisionComponent::GetScale() const { return scale_; }
    void CollisionComponent::SetScale(Vector2D scale) { scale_ = scale; }

    bool CollisionComponent::IsColliding() const { return isColliding_; }
    void CollisionComponent::SetColliding(bool isColliding) { isColliding_ = isColliding; }

    // Create Axis Aligned Bounding Box (AABB) collision for the object
    AABB CollisionComponent::CreateAABB(const Vector2D& position) const
    {
        Vector2D minPoint = { position.x - size_.x * scale_.x, position.y - size_.y * scale_.y };
        Vector2D maxPoint = { position.x + size_.x * scale_.x, position.y + size_.y * scale_.y };

        return AABB(minPoint, maxPoint);
    }

    // Get Axis Aligned Bounding Box for the object
    const AABB& CollisionComponent::GetAABB() const { return aabb_; }

    // Set a new Axis Aligned Bounding Box for the object
    void CollisionComponent::SetAABB(const AABB& aabb)
    {
        position_ = aabb.GetMin();
        size_ = { aabb.GetWidth(), aabb.GetHeight() };
    }

    // Update the AABB based on current position, size, and scale
    void CollisionComponent::UpdateAABB() {
        Vector2D halfX(size_.x * scale_.x * 0.5f, 0); // half width
        Vector2D halfY(0, size_.y * scale_.y * 0.5f); // half height

        Vector2D bottomLeft = position_ - halfX - halfY;
        Vector2D topRight = position_ + halfX + halfY;

        aabb_ = AABB(bottomLeft, topRight);
    }

    // Create Circle collision for the object
    Circle CollisionComponent::CreateCircle(const Vector2D& position) const
    {
        float radius = size_.x * 0.5f * scale_.x;
        return Circle(position, radius);
    }

    // get the circle collision for the object
    const Circle& CollisionComponent::GetCircle() const { return circle_; }

    // Set a new circle collision for the object
    void CollisionComponent::SetCircle(const Circle& circle)
    {
        circle_ = circle;
        position_ = circle.GetCenter();
        size_ = Vector2D(circle.GetRadius() * 2, circle.GetRadius() * 2);
    }

    void CollisionComponent::UpdateCircle()
    {
        circle_ = CreateCircle(position_);
    }

}