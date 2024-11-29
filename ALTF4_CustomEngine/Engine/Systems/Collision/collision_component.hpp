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
    Line,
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
            : collisionType_(CollisionType::None), position(0, 0), size(0, 0), scale(1, 1)
                , isColliding_(false), aabb_(), isStatic(false), enableReflection(true) {}

            // Parameterized constructor
            CollisionComponent(CollisionType type_)
                : collisionType_(type_), position(0, 0), size(0, 0), scale(1, 1)
                , isColliding_(false), aabb_(), isStatic(false), enableReflection(true) {}

            // Create collider type for object
            void CreateCollider(CollisionType type);

            // Get collision type of object
            CollisionType GetCollisionType() const;

            // set collision type of object
            void SetCollisionType(CollisionType type_);

            // Check if object is colliding or not
            bool IsColliding() const;

            // set object colliding status
            void SetColliding(bool isColliding_);

            // check for static collision
            bool CheckStaticCollision(const CollisionComponent& other) const;

            // Create Axis Aligned Bounding Box collision for the object
            AABB CreateAABB(const Vector2D& pos) const;

            // get the Axis Align Bounding Box for the object
            const AABB& GetAABB() const;

            // Set a new Axis Aligned Bounding Box for the object
            void SetAABB(const AABB& aabb);

            // Update Axis Aligned Bounding Box for the object
            void UpdateAABB();

            // Create Circle collision for the object
            Circle CreateCircle(const Vector2D& newPosition) const;

            // get the circle collision for the object
            const Circle& GetCircle() const;

            // Set a new circle collision for the object
            void SetCircle(const Circle& circle);

            // Update Circle collision for the object
            void UpdateCircle();

            // Create Line collision for the object
            LineSegment CreateLine(const Vector2D& newPosition) const;

            // get the Line collision for the object
            const LineSegment& GetLine() const;

            // Set a new Line collision for the object
            void SetLine(const LineSegment& line);

            // Update Line collision for the object
            void UpdateLine();

            // Get collision targets if any
            std::vector<size_t> const& GetTargets() const;

            // Store the specific object's type 
            //int collidedWithType;

            // Store the specific object's ID
            //int collidedWithID;

            Vector2D    position;                   // position of collision
            Vector2D    size;                       // size of collision
            Vector2D    scale;                      // scale of collision
                                                    
            bool isStatic;				            // static modifier
            bool enableReflection;                  // check for reflection behavior
            float collisionBuffer = 100.0f;         // buffer for collision
            float rotation = 0.0f;                  // rotation (radians)
            std::vector<size_t> collisionTargets;   // target for collision

        private:

            CollisionType       collisionType_;           // object collision type

            AABB                aabb_;              // store AABB collision
            Circle              circle_;            // store Circle collision
            LineSegment         line_;              // store Line collision

            bool                isColliding_;       // collision state
    };
}

#endif// __COLLISION_COMPONENT_H__
