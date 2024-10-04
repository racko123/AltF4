/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision_component.hpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains declarations for Collision Component class that handles all
            the collision data.
\log        20/09/24 - Created file
            27/09/24 - Improved naming conventions
*/
//========================================================================================//

// Header Guard
#ifndef __COLLISION_COMPONENT_H__ 
#define __COLLISION_COMPONENT_H__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../../Components/component.hpp"
#include "../Transform/transform_component.hpp"
#include "collision.hpp"
    
//===================//
//  DECLARATIONS
//===================//

// Collision Type class
enum class CollisionType
{
    None,
    Rectangle,
    Circle
};

// Object Type class
enum class ObjectType
{
    None,
    Player,
    Enemy,
    Obstacle
};

namespace Engine
{

    class CollisionComponent : public Component
    {
        public:

            // Default constructor
            CollisionComponent()
            : collisionType_(CollisionType::None), position_(0, 0), size_(0, 0), scale_(1, 1), isColliding_(false), aabb_() {}

            // Parameterized constructor
            CollisionComponent(CollisionType type_)
                : collisionType_(type_), position_(0, 0), size_(0, 0), scale_(1, 1), isColliding_(false), aabb_() {}

            // Create collider type for object
            void CreateCollider(CollisionType type);

            // Get collision type of object
            CollisionType GetCollisionType() const;

            // set collision type of object
            void SetCollisionType(CollisionType type_);

            // Get positon of Axis Align Bounding Box
            Vector2D GetPosition() const;

            // set positon of Axis Align Bounding Box
            void SetPosition(Vector2D position_);

            // Get size of Axis Align Bounding Box
            Vector2D GetSize() const;

            // set size of Axis Align Bounding Box
            void SetSize(Vector2D size_);

            // Get scale of Axis Align Bounding Box
            Vector2D GetScale() const;

            // set scale of Axis Align Bounding Box
            void SetScale(Vector2D scale_);

            // Check if object is colliding or not
            bool IsColliding() const;

            // set object colliding status
            void SetColliding(bool isColliding_);

            // Create Axis Aligned Bounding Box collision for the object
            AABB CreateAABB(const Vector2D& position) const;

            // get the Axis Align Bounding Box for the object
            const AABB& GetAABB() const;

            // Set a new Axis Aligned Bounding Box for the object
            void SetAABB(const AABB& aabb);

            // Update Axis Aligned Bounding Box for the object
            void UpdateAABB();

            // Create Circle collision for the object
            Circle CreateCircle(const Vector2D& position) const;

            // get the circle collision for the object
            const Circle& GetCircle() const;

            // Set a new circle collision for the object
            void SetCircle(const Circle& circle);

            // Update Circle collision for the object
            void UpdateCircle();

            // Store the specific object's type 
            //int collidedWithType;

            // Store the specific object's ID
            //int collidedWithID;

    private:

        CollisionType collisionType_;       // object collision type

        Vector2D    position_;              // position of collision
        Vector2D    size_;                  // size of collision
        Vector2D    scale_;                 // scale of collision

        AABB        aabb_;                  // store AABB collision
        Circle      circle_;                // store Circle collision

        bool        isColliding_;           // collision state

    };
}

#endif// __COLLISION_COMPONENT_H__
