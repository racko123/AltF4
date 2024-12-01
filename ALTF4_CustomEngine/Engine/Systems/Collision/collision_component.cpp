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
        Vector2D minPoint = { pos.x - size.x * fabs(scale.x), pos.y - size.y * fabs(scale.y) };
        Vector2D maxPoint = { pos.x + size.x * fabs(scale.x), pos.y + size.y * fabs(scale.y) };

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
        Vector2D halfX(size.x * fabs(scale.x) * 0.5f, 0); // half width
        Vector2D halfY(0, size.y * fabs(scale.y) * 0.5f); // half height

        Vector2D bottomLeft = position - halfX - halfY;
        Vector2D topRight = position + halfX + halfY;

        aabb_ = AABB(bottomLeft, topRight);
    }

    // Create Circle collision for the object
    Circle CollisionComponent::CreateCircle(const Vector2D& newPosition) const
    {
        float radius = fabs(scale.x) * 0.5f * fabs(scale.x);
        return Circle(newPosition, radius);
    }

    // get the circle collision for the object
    const Circle& CollisionComponent::GetCircle() const { return circle_; }

    // Set a new circle collision for the object
    void CollisionComponent::SetCircle(const Circle& circle)
    {
        circle_ = circle;
        position = circle.center;
        size = Vector2D(circle.radius * 2, circle.radius * 2);
    }

    void CollisionComponent::UpdateCircle()
    {
        circle_ = CreateCircle(position);
    }

    LineSegment CollisionComponent::CreateLine(const Vector2D& newPosition) const
    {
        Vector2D startPt = { newPosition.x - size.x * fabs(scale.x) * 0.5f,
                             newPosition.y - size.y * fabs(scale.y) * 0.5f };

        Vector2D endPt   = { newPosition.x + size.x * fabs(scale.x) * 0.5f,
                             newPosition.y + size.y * fabs(scale.y) * 0.5f };

        return LineSegment(startPt, endPt);
    }

    // get the Line collision for the object
    const LineSegment& CollisionComponent::GetLine() const { return line_; }

    // Set a new Line collision for the object
    void CollisionComponent::SetLine(const LineSegment& line)
    {
        line_ = line;
        position = Vector2D((line.start.x + line.end.x) * 0.5f, (line.start.y + line.end.y) * 0.5f);

        // Update size based on the length of the line (?)
        float length = sqrtf((line.end.x - line.start.x) * (line.end.x - line.start.x) +
                             (line.end.y - line.start.y) * (line.end.y - line.start.y));

        size = Vector2D(length, 0.0f);

    }

    // Update Line collision for the object
    void CollisionComponent::UpdateLine()
    {
        line_ = CreateLine(position);
    }

    std::vector<size_t> const& CollisionComponent::GetTargets() const
    {
        return collisionTargets;
    }
}