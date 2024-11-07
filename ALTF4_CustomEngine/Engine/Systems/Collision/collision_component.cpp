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

    bool CollisionComponent::IsColliding() const { return isColliding_; }
    void CollisionComponent::SetColliding(bool isColliding) { isColliding_ = isColliding; }

    bool CollisionComponent::CheckStaticCollision(const CollisionComponent& other) const {

        // maintain collision if both objects are static and colliding
        if (isStatic && other.isStatic && IsColliding()) { return true; }

        return false;

    }

    // Create Axis Aligned Bounding Box (AABB) collision for the object
    AABB CollisionComponent::CreateAABB(const Vector2D& pos) const
    {
        Vector2D minPoint = { pos.x - size.x * scale.x, pos.y - size.y * scale.y };
        Vector2D maxPoint = { pos.x + size.x * scale.x, pos.y + size.y * scale.y };

        return AABB(minPoint, maxPoint);
    }

    // Get Axis Aligned Bounding Box for the object
    const AABB& CollisionComponent::GetAABB() const { return aabb_; }

    // Set a new Axis Aligned Bounding Box for the object
    void CollisionComponent::SetAABB(const AABB& aabb)
    {
        position = aabb.min;
        size = { aabb.GetWidth(), aabb.GetHeight() };
    }

    // Update the AABB based on current position, size, and scale
    void CollisionComponent::UpdateAABB()
    {
        Vector2D halfX(size.x * scale.x * 0.5f, 0); // half width
        Vector2D halfY(0, size.y * scale.y * 0.5f); // half height

        Vector2D bottomLeft = position - halfX - halfY;
        Vector2D topRight = position + halfX + halfY;

        aabb_ = AABB(bottomLeft, topRight);
    }

    // Create Circle collision for the object
    /*Circle CollisionComponent::CreateCircle(const Vector2D& position) const
    {
        float radius = size_.x * 0.5f * scale_.x;
        return Circle(position, radius);
    }*/

    // get the circle collision for the object
    //const Circle& CollisionComponent::GetCircle() const { return circle_; }

    // Set a new circle collision for the object
    /*void CollisionComponent::SetCircle(const Circle& circle)
    {
        circle_ = circle;
        position_ = circle.GetCenter();
        size_ = Vector2D(circle.GetRadius() * 2, circle.GetRadius() * 2);
    }*/

    /*void CollisionComponent::UpdateCircle()
    {
        circle_ = CreateCircle(position_);
    }*/

}