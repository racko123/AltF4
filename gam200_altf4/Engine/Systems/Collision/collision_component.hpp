/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision_component.hpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains declarations for Collision Component class that handles all
            the collision data.
\log        20/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COLLISION_COMPONENT_H__ 
#define __COLLISION_COMPONENT_H__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../../Components/component.hpp"
#include "../Transform/transform_component.hpp"
#include "collision.hpp"
    
//===================//
//  DECLARATIONS
//===================//

enum class CollisionType
{
    None,
    Circle,
    Rectangle
};

namespace Engine
{

    class CollisionComponent : public Component
    {
        public:

            // Default constructor
            CollisionComponent();

            // Parameterized constructor
            CollisionComponent(CollisionType type_);

            void CreateCollider(CollisionType type);

            std::string Serialize() override;
            void Deserialize(std::string const& data_);

            // Getters and Setters
            CollisionType GetCollisionType() const;
            void SetCollisionType(CollisionType type_);

            Vector2D GetSize() const;
            void SetSize(Vector2D size_);

            bool IsTriggered() const;
            void SetTriggered(bool isTriggered_);

            AABB GetAABB(const Vector2D& position) const;
            void SetAABB(const AABB& aabb);


    private:

        CollisionType collisionType_;

        // Rectangle: width and height
        // Circle   : radius
        Vector2D    size_;

        bool        isTriggered_;

    };
}

#endif __COLLISION_COMPONENT_H__
