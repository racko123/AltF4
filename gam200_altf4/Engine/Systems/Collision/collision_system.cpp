/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision_system.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file contains definitions for Collision System class that handles all
			the processes of collision component data.
\log        20/09/24 - Created file
            27/09/24 - Made changes to solve frame by frame issue
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "collision_system.hpp"

namespace Engine
{

    void CollisionSystem::Initialise()
    {
        // Register the CollisionComponent with the ComponentManager
        //    - allows interaction between CollisionSystem and CollisionComponents
        COMPONENT_MANAGER.RegisterComponent<CollisionComponent>("CollisionComponent");
    }

    void CollisionSystem::Update()
    {
        UpdateColliderPositions();
        DetectCollisions();
        ProcessCollisions();
    }

    void CollisionSystem::Terminate()
    {
        // clear previous frame collision pair
        collisionPairs.clear();
    }

    bool CollisionSystem::CheckCollision(CollisionComponent& collider1, CollisionComponent& collider2)
    {
        auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        auto& physicsPool   = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

        std::vector<size_t> activeCollisionObjects = collisionPool.GetAllActiveObjectIndexes();

        AABB aabb1 = collider1.CreateAABB(collider1.GetPosition());
        AABB aabb2 = collider2.CreateAABB(collider2.GetPosition());

        float firstTimeOfCollision = 0;
        bool collisionDetected = false;

        for (size_t i = 0; i < activeCollisionObjects.size(); ++i) {
            size_t objectA = activeCollisionObjects[i];

            auto& collisionA = collisionPool.GetObjectReference(objectA);
            auto& transformA = transformPool.GetObjectReference(objectA);
            auto& physicsA   = physicsPool.GetObjectReference(objectA);

            for (size_t j = 0; j < activeCollisionObjects.size(); ++j) {

                if (i == j) { continue; }

                size_t objectB = activeCollisionObjects[j];

                auto& collisionB = collisionPool.GetObjectReference(objectB);
                auto& transformB = transformPool.GetObjectReference(objectB);
                auto& physicsB   = physicsPool.GetObjectReference(objectB);

                // Perform AABB collision check and update time of collision
                if (CheckAABBCollision(aabb1, physicsA.velocity_, aabb2, physicsB.velocity_, firstTimeOfCollision)) 
                {
                    collisionDetected = true;
                    std::cout << "collided" << std::endl;
                }
            }
        }

        // Return true if any collision is detected
        return collisionDetected;
    }

    void CollisionSystem::ResolveCollision(CollisionComponent& collider1, CollisionComponent& collider2,
        PhysicsComponent& physics1, PhysicsComponent& physics2)
    {
        Vector2D collisionNormal = collider2.GetPosition() - collider1.GetPosition();
        if (collisionNormal.x == 0 && collisionNormal.y == 0)
        {
            collisionNormal = Vector2D(1, 0);
        }
        else
        {
            NormalizeVector(collisionNormal, collisionNormal);
        }

        Vector2D relativeVelocity = physics2.velocity_ - physics1.velocity_;
        float velocityAlongNormal = ComputeDotProduct(relativeVelocity, collisionNormal);

        if (velocityAlongNormal > 0)
            return;

        float restitution = 0.8f;
        float impulseMagnitude = -(1 + restitution) * velocityAlongNormal;
        impulseMagnitude /= 1 / physics1.mass_ + 1 / physics2.mass_;

        Vector2D impulse = collisionNormal * impulseMagnitude;
        physics1.velocity_ -= impulse / physics1.mass_;
        physics2.velocity_ += impulse / physics2.mass_;
    }

    void CollisionSystem::UpdateColliderPositions()
    {
        auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

        for (size_t index : collisionPool.GetAllActiveObjectIndexes())
        {
            if (transformPool.IsObjectActive(index))
            {
                TransformComponent& transform = transformPool.GetObjectReference(index);
                CollisionComponent& collision = collisionPool.GetObjectReference(index);
                collision.SetPosition(transform.position_);
            }
        }
    }

    void CollisionSystem::DetectCollisions()
    {
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

        for (size_t i : collisionPool.GetAllActiveObjectIndexes())
        {
            CollisionComponent& collider1 = collisionPool.GetObjectReference(i);
            collider1.SetColliding(false);

            for (size_t j : collisionPool.GetAllActiveObjectIndexes())
            {
                if (i != j)
                {
                    CollisionComponent& collider2 = collisionPool.GetObjectReference(j);

                    if (CheckCollision(collider1, collider2))
                    {
                        collider1.SetColliding(true);
                        collider2.SetColliding(true);
                        collisionPairs.emplace_back(i, j);
                    }
                }
            }
        }
    }

    void CollisionSystem::ProcessCollisions()
    {
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        auto& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

        for (const auto& pair : collisionPairs)
        {
            if (physicsPool.IsObjectActive(pair.object1Index) && physicsPool.IsObjectActive(pair.object2Index))
            {
                CollisionComponent& collider1 = collisionPool.GetObjectReference(pair.object1Index);
                PhysicsComponent& physics1 = physicsPool.GetObjectReference(pair.object1Index);

                CollisionComponent& collider2 = collisionPool.GetObjectReference(pair.object2Index);
                PhysicsComponent& physics2 = physicsPool.GetObjectReference(pair.object2Index);

                ResolveCollision(collider1, collider2, physics1, physics2);
            }
        }
    }

} //end of namespace Engine