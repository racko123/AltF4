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

    std::string CollisionComponent::Serialize()
    {
        std::ostringstream oss_;

        oss_ << "CollisionComponent: " << std::endl;
        oss_ << "Type: " << static_cast<int>(collisionType_) << std::endl;
        oss_ << "Size: (" << size_.x << ", " << size_.y << ")" << std::endl;
        oss_ << "IsTriggered: " << isTriggered_ << std::endl;

        return oss_.str();
    }

    void CollisionComponent::Deserialize(std::string const& data)
    {
        //UNREFERENCED_PARAMETER(data);
        std::istringstream iss_(data);
        std::string line_;

        while (std::getline(iss_, line_))
        {

            if (line_.find("Type: ") != std::string::npos)
            {
                int typeInt_ = std::stoi(line_.substr(line_.find(":") + 1));
                collisionType_ = static_cast<CollisionType>(typeInt_);
            }

            else if (line_.find("Size: ") != std::string::npos)
            {
                size_ = Vector2D(std::stof(line_.substr(line_.find("(") + 1, line_.find(",") - line_.find("(") - 1)),
                    std::stof(line_.substr(line_.find(",") + 2, line_.find(")") - line_.find(",") - 1)));
            }

            else if (line_.find("IsTriggered: ") != std::string::npos)
            {
                isTriggered_ = (line_.substr(line_.find(":") + 1) == "true");
            }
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