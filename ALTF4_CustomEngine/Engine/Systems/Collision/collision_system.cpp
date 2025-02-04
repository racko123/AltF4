/*========================================================================================//
|  All content � 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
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

//===================//
//  DEFINITIONS
//===================//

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
        // clear vectors
        potentialPairs.clear();
        reflectionPairs.clear();

        // list of all active collision components
        ObjectPool<CollisionComponent>& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        ObjectPool<PhysicsComponent>& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();
        ObjectPool<TransformComponent>& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();

        for (int x = 0; x < Window::GLFWApplication::fixedTimeSteps; ++x)
        {
            // Get a list of collision components to process
            //std::vector<size_t> activeComponents = GetActiveCollisionComponents(collisionPool, transformPool);

            // Update each collision components collider
            UpdateColliderPositions(collisionPool, physicsPool, transformPool);

            // Set all the collision flags for each component to false (reset)
            ResetCollisionFlags(collisionPool);

            // Create a vector of "possible" collision pairs
            potentialPairs = CreatePotentialPairs(collisionPool, transformPool);

            // Validate each collision pair to ensure no duplicates
            std::vector<CollisionPair> validatedPairs = ValidateCollisionPairs(potentialPairs);

            // Process each collision pair
            // Reflections is processed here
            std::vector<CollisionPair> collidingPairs = ProcessCollisions(validatedPairs, collisionPool, physicsPool);

            // Check if each collision pair need to be reflected
            //std::vector<CollisionPair> filteredPairs = FilterReflectionPairs(
            //    collidingPairs, collisionPool);

            // Process the reflection vector for remaining vectors
            // ProcessReflectionPairs(collisionPool, physicsPool, filteredPairs);
        }

    }

    void CollisionSystem::DrawDebug()
    {

        // Get the component pools
        auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
        auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
        auto& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

        // Update collider positions for debug even if the game is not playing
        if (SCENE_MANAGER.GetCurrentGameState() != GameState::Playing)
        {
            UpdateColliderPositions(collisionPool, physicsPool, transformPool);
        }

        Matrix3x3 cameraTransform;
        if (SCENE_MANAGER.GetCurrentGameState() == GameState::Playing)
        {
            cameraTransform = CAMERA_MANAGER.GetActiveCameraMatrix();
        }
        else
        {
            cameraTransform = CAMERA_MANAGER.GetEditorCameraMatrix();
        }

        // Iterate through all active collision components and draw their debug information
        for (size_t index : collisionPool.GetAllActiveObjectIndexes())
        {
            if (transformPool.IsObjectActive(index))
            {
                CollisionComponent& collisionComponent = collisionPool.GetObjectReference(index);
                TransformComponent& transformComponent = transformPool.GetObjectReference(index);

                // AXIS ALIGN BOUNDING BOX
                if (collisionComponent.GetCollisionType() == CollisionType::Rectangle)
                {
                    // Draw the collider based on its collision state
                    if (collisionComponent.IsColliding())
                    {
                        GRAPHICS_MANAGER.DebugDrawSquare(
                            ASSET_MANAGER.GetShader("color"),
                            transformComponent.position,
                            Vector2D(
                                collisionComponent.size.x * collisionComponent.scale.x,
                                collisionComponent.size.y * collisionComponent.scale.y
                            ),
                            cameraTransform,
                            0.0f,
                            PresetColor::COLOR_GREEN
                        );
                    }
                    else
                    {
                        GRAPHICS_MANAGER.DebugDrawSquare(
                            ASSET_MANAGER.GetShader("color"),
                            transformComponent.position,
                            Vector2D(
                                collisionComponent.size.x * collisionComponent.scale.x,
                                collisionComponent.size.y * collisionComponent.scale.y
                            ),
                            cameraTransform,
                            0.0f,
                            PresetColor::COLOR_RED
                        );
                    }
                }

                // CIRCLE
                else if (collisionComponent.GetCollisionType() == CollisionType::Circle)
                {
                    // Draw the collider based on its collision state
                    if (collisionComponent.IsColliding())
                    {
                        GRAPHICS_MANAGER.DebugDrawCircle(
                            ASSET_MANAGER.GetShader("color"),
                            transformComponent.position,
                            collisionComponent.GetCircle().radius,
                            cameraTransform,
                            PresetColor::COLOR_GREEN
                        );
                    }
                    else
                    {
                        GRAPHICS_MANAGER.DebugDrawCircle(
                            ASSET_MANAGER.GetShader("color"),
                            transformComponent.position,
                            collisionComponent.GetCircle().radius,
                            cameraTransform,
                            PresetColor::COLOR_RED
                        );
                    }
                }

                // LINE
                else if (collisionComponent.GetCollisionType() == CollisionType::Line)
                {
                    // Draw the collider based on its collision state
                    if (collisionComponent.IsColliding())
                    {
                        GRAPHICS_MANAGER.DebugDrawLine(
                            ASSET_MANAGER.GetShader("color"),
                            collisionComponent.GetLine().start,
                            collisionComponent.GetLine().end,
                            cameraTransform,
                            collisionComponent.GetLine().GetLength(),
                            PresetColor::COLOR_GREEN
                        );
                    }
                    else
                    {
                        GRAPHICS_MANAGER.DebugDrawLine(
                            ASSET_MANAGER.GetShader("color"),
                            collisionComponent.GetLine().start,
                            collisionComponent.GetLine().end,
                            cameraTransform,
                            collisionComponent.GetLine().GetLength(),
                            PresetColor::COLOR_RED
                        );
                    }
                }
            }
        }
    }

    void CollisionSystem::Terminate()
    {
        // clear previous frame data
        //collisionPairs.clear();
        potentialPairs.clear();
        reflectionPairs.clear();
    }

    /*std::vector<size_t> CollisionSystem::GetActiveCollisionComponents(
        ObjectPool<CollisionComponent>& collisionPool,
        ObjectPool<TransformComponent>& transformPool)
    {

        std::vector<size_t> activeComponents;
        for (size_t index : collisionPool.GetAllActiveObjectIndexes())
        {
            if (transformPool.IsObjectActive(index))
            {
                activeComponents.push_back(index);
            }
        }

        return activeComponents;
    }*/

    void CollisionSystem::UpdateColliderPositions(ObjectPool<CollisionComponent>& collisionPool,
        ObjectPool<PhysicsComponent>& physicsPool, ObjectPool<TransformComponent>& transformPool)
    {
        // update positions of all ACTIVE collision components based on transform components
        for (size_t index : collisionPool.GetAllActiveObjectIndexes())
        {
            if (physicsPool.IsObjectActive(index) && transformPool.IsObjectActive(index))
            {
                CollisionComponent& collision = collisionPool.GetObjectReference(index);
                TransformComponent& transform = transformPool.GetObjectReference(index);

                collision.position = transform.position;
                collision.size = Vector2D(fabs(transform.scale.x), fabs(transform.scale.y));

                collision.UpdateAABB();
            }
        }
    }

    void CollisionSystem::ResetCollisionFlags(ObjectPool<CollisionComponent>& collisionPool)
    {
        // Reset the collision flags for all active collision components
        for (size_t index : collisionPool.GetAllActiveObjectIndexes())
        {
            CollisionComponent& collision = collisionPool.GetObjectReference(index);
            collision.collisionTargets.clear();
            collision.SetColliding(false);
        }
    }

    std::vector<CollisionPair> CollisionSystem::CreatePotentialPairs(ObjectPool<CollisionComponent>& collisionPool,
        ObjectPool<TransformComponent>& transformPool)
    {
        for (auto const& [layerName, layer] : GAME_OBJECT_MANAGER.GetLayers())
        {
            // layer name must have the "Collision" to be processed
            if (layerName.find("Collision") == std::string::npos) continue;

            std::vector<size_t> activeObjects = layer.GetAllGameObjects();

            // iterating all ACTIVE collision components
            for (size_t i = 0; i < activeObjects.size(); ++i)
            {
                size_t objectA = activeObjects[i];//collisionPool.GetAllActiveObjectIndexes()[i];

                if (collisionPool.IsObjectActive(objectA) && transformPool.IsObjectActive(objectA))
                {
                    auto& colliderA = collisionPool.GetObjectReference(objectA);
                    auto& transformA = transformPool.GetObjectReference(objectA);

                    // update position and size of AABB collider A
                    colliderA.position = transformA.position;
                    colliderA.size = Vector2D(fabs(transformA.scale.x), fabs(transformA.scale.y));

                    colliderA.UpdateAABB();


                    for (size_t j = i + 1; j < activeObjects.size(); ++j)
                    {
                        size_t objectB = activeObjects[j];

                        if (collisionPool.IsObjectActive(objectB) && transformPool.IsObjectActive(objectB))
                        {
                            auto& colliderB = collisionPool.GetObjectReference(objectB);
                            auto& transformB = transformPool.GetObjectReference(objectB);

                            // update position and size of AABB collider B
                            colliderB.position = transformB.position;
                            colliderB.size = Vector2D(fabs(transformB.scale.x), fabs(transformB.scale.y));

                            colliderB.UpdateAABB();

                            if (IsInRange(colliderA, colliderB, colliderA.collisionBuffer))
                            {
                                potentialPairs.emplace_back(objectA, objectB);
                            }
                        }
                    }
                }
            }
        }
        //std::cout << "Pair: " << potentialPairs.size() << std::endl;
        return potentialPairs;

    }

    std::vector<CollisionPair> CollisionSystem::ValidateCollisionPairs(
        const std::vector<CollisionPair>& collisionPairs)
    {

        std::vector<CollisionPair> validatedPairs;
        std::vector<std::pair<size_t, size_t>> processedPairs;

        for (const auto& pair : collisionPairs)
        {
            // maller index is always first to prevent duplicates
            size_t minIndex = std::min(pair.objectAIndex, pair.objectBIndex);
            size_t maxIndex = std::max(pair.objectAIndex, pair.objectBIndex);

            // check if the pair already exists in processedPairs
            bool isDuplicate = false;

            for (const auto& processedPair : processedPairs)
            {
                if (processedPair.first == minIndex && processedPair.second == maxIndex)
                {
                    isDuplicate = true;
                    break;
                }
            }

            // if the pair is not a duplicate, add to both processedPairs and validatedPairs
            if (!isDuplicate)
            {
                processedPairs.emplace_back(minIndex, maxIndex);
                validatedPairs.emplace_back(pair);
            }
        }

        return validatedPairs;
    }

    std::vector<CollisionPair> CollisionSystem::ProcessCollisions(
        const std::vector<CollisionPair>& validatedPairs,
        ObjectPool<CollisionComponent>& collisionPool,
        ObjectPool<PhysicsComponent>& physicsPool)
    {
        std::vector<CollisionPair> collidingPairs;

        for (const auto& pair : validatedPairs)
        {
            CollisionComponent& colliderA = collisionPool.GetObjectReference(pair.objectAIndex);
            CollisionComponent& colliderB = collisionPool.GetObjectReference(pair.objectBIndex);

            // check for physics component
            if (collisionPool.IsObjectActive(pair.objectAIndex) &&
                collisionPool.IsObjectActive(pair.objectBIndex))
            {
                // check for physics component within object
                bool hasPhysicsA = physicsPool.IsObjectActive(pair.objectAIndex);
                bool hasPhysicsB = physicsPool.IsObjectActive(pair.objectBIndex);

                // check if both obj have physics component
                if (hasPhysicsA && hasPhysicsB)
                {
                    PhysicsComponent& physicsA = physicsPool.GetObjectReference(pair.objectAIndex);
                    PhysicsComponent& physicsB = physicsPool.GetObjectReference(pair.objectBIndex);

                    //Vector2D normalAtCollision = { 0,0 };

                    if (CheckCollision(colliderA, colliderB, physicsA, physicsB))
                    {
                        colliderA.SetColliding(true);
                        colliderB.SetColliding(true);
                        colliderA.collisionTargets.push_back(pair.objectBIndex);
                        colliderB.collisionTargets.push_back(pair.objectAIndex);

                        //enemy and wall
                        if (((!colliderA.isStatic && !colliderA.enableReflection) && (colliderB.isStatic && colliderB.enableReflection)) ||
                            ((!colliderB.isStatic && !colliderB.enableReflection) && (colliderA.isStatic && colliderA.enableReflection)) ||

                            //bullet and wall
                            (!colliderA.isStatic && colliderA.enableReflection && colliderB.isStatic && colliderB.enableReflection) ||
                            (!colliderB.isStatic && colliderB.enableReflection && colliderA.isStatic && colliderA.enableReflection))

                            //enemy and enemy
                            //(!colliderA.isStatic && !colliderA.enableReflection && !colliderB.isStatic && !colliderB.enableReflection) ||

                            //bullet and bullet
                            //(!colliderA.isStatic && colliderA.enableReflection && !colliderB.isStatic && colliderB.enableReflection) ||
                            //(!colliderB.isStatic && colliderB.enableReflection && !colliderA.isStatic && colliderA.enableReflection))

                            ResolvePenetration(colliderA, colliderB, physicsA, physicsB);

                        collidingPairs.push_back(pair);
                    }
                }
            }
            // check for static collisions
            else if (colliderA.isStatic || colliderB.isStatic)
            {
                colliderA.SetColliding(true);
                colliderB.SetColliding(true);
                colliderA.collisionTargets.push_back(pair.objectBIndex);
                colliderB.collisionTargets.push_back(pair.objectAIndex);
                collidingPairs.push_back(pair);
            }
        }

        return collidingPairs;
    }

    std::vector<CollisionPair> CollisionSystem::FilterReflectionPairs(
        const std::vector<CollisionPair>& collisionPairs,
        ObjectPool<CollisionComponent>& collisionPool)
    {

        for (const auto& pair : collisionPairs)
        {
            CollisionComponent& colliderA = collisionPool.GetObjectReference(pair.objectAIndex);
            CollisionComponent& colliderB = collisionPool.GetObjectReference(pair.objectBIndex);

            if (colliderA.enableReflection && colliderB.enableReflection)
            {
                reflectionPairs.push_back(pair);
            }
        }

        return reflectionPairs;

    }

    void CollisionSystem::ProcessReflectionPairs(ObjectPool<CollisionComponent>& collisionPool,
        ObjectPool<PhysicsComponent>& physicsPool, const std::vector<CollisionPair>& reflectionVector)
    {
        // iterate through reflection collision pairs
        for (const auto& pair : reflectionVector)
        {
            CollisionComponent& colliderA = collisionPool.GetObjectReference(pair.objectAIndex);
            CollisionComponent& colliderB = collisionPool.GetObjectReference(pair.objectBIndex);

            PhysicsComponent& physicsA = physicsPool.GetObjectReference(pair.objectAIndex);
            PhysicsComponent& physicsB = physicsPool.GetObjectReference(pair.objectBIndex);

            // processing reflection for respective collision pair
            ResolveReflection(colliderA, colliderB, physicsA, physicsB);
        }
    }

    // resolve collision between 2 specified objects
    //void CollisionSystem::ResolveCollision(CollisionComponent& collider1, CollisionComponent& collider2,
    //    PhysicsComponent& physics1, PhysicsComponent& physics2)
    //{
    //    // calculate the normal vector of the collision
    //    Vector2D collisionNormal = collider2.position - collider1.position;

    //    // check if the collision normal is a zero vector
    //    if (collisionNormal.x == 0 && collisionNormal.y == 0)
    //    {
    //        collisionNormal = Vector2D(1, 0);
    //    }
    //    else
    //    {
    //        NormalizeVector(collisionNormal, collisionNormal);
    //    }
    //    // calculate the relative velocity of the colliding objects
    //    Vector2D relativeVelocity = physics2.velocity - physics1.velocity;

    //    // calculate the velocity along the normal direction
    //    float velocityAlongNormal = ComputeDotProduct(relativeVelocity, collisionNormal);

    //    // if velocities are separating, no resolution is needed
    //    if (velocityAlongNormal > 0)
    //        return;

    //    // calculate the change in momentum (impulse) of an object
    //    float restitution = 0.8f;
    //    float impulseMagnitude = -(1 + restitution) * velocityAlongNormal;
    //    impulseMagnitude /= 1 / physics1.mass + 1 / physics2.mass;

    //    // apply the change in momentum (impulse) to change velocity
    //    Vector2D impulse = collisionNormal * impulseMagnitude;
    //    physics1.velocity -= impulse / physics1.mass;
    //    physics2.velocity += impulse / physics2.mass;
    //}

    // update the positions of all colliders based on their transform components
    //void CollisionSystem::UpdateColliderPositions()
    //{
    //    // references to the transform and collision component pools
    //    auto& transformPool = COMPONENT_MANAGER.GetComponentPool<TransformComponent>();
    //    auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();

    //    // iterating all ACTIVE collision components
    //    for (size_t index : collisionPool.GetAllActiveObjectIndexes())
    //    {
    //        // check if got corresponding active transform component
    //        if (transformPool.IsObjectActive(index))
    //        {
    //            // reference to the transform and collision components
    //            TransformComponent& transform = transformPool.GetObjectReference(index);
    //            CollisionComponent& collision = collisionPool.GetObjectReference(index);

    //            // update collision component position to match in transfom
    //            collision.position = transform.position;
    //            collision.size = transform.scale;

    //            // update current AABB
    //            collision.UpdateAABB();
    //        }
    //    }
    //}

    // detect collisions between all active colliders
    //void CollisionSystem::DetectCollisions()
    //{
    //    auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
    //    auto& physicsPool = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

    //    for (auto const& [layerName, layer] : GAME_OBJECT_MANAGER.GetLayers())
    //    {
    //        // layer name must have the "Collision" to be processed
    //        if (layerName.find("Collision") == std::string::npos) continue;

    //        std::vector<size_t> game_objects = layer.GetAllGameObjects();

    //        // reset collision states
    //        for (size_t index : game_objects)
    //        {
    //            if (collisionPool.IsObjectActive(index) == false) continue;
    //            CollisionComponent& collision = collisionPool.GetObjectReference(index);
    //z
    //            collision.SetColliding(false);
    //        }

    //        // check collision detection
    //        for (size_t i = 0; i < game_objects.size(); ++i)
    //        {
    //            size_t objectA = game_objects[i];
    //            if (collisionPool.IsObjectActive(objectA) == false ||
    //                physicsPool.IsObjectActive(objectA) == false) continue;

    //            auto& colliderA = collisionPool.GetObjectReference(objectA);
    //            auto& physicsA = physicsPool.GetObjectReference(objectA);

    //            for (size_t j = i + 1; j < game_objects.size(); ++j)
    //            {
    //                size_t objectB = game_objects[j];
    //                if (collisionPool.IsObjectActive(objectB) == false ||
    //                    physicsPool.IsObjectActive(objectB) == false) continue;

    //                auto& colliderB = collisionPool.GetObjectReference(objectB);
    //                auto& physicsB = physicsPool.GetObjectReference(objectB);

    //                // broad phase collision check
    //                Vector2D pos_diff = colliderB.position - colliderA.position;

    //                Vector2D a = Vector2D(colliderA.size.x * colliderA.scale.x, colliderA.size.y * colliderA.scale.y);
    //                Vector2D b = Vector2D(colliderB.size.x * colliderB.scale.x, colliderB.size.y * colliderB.scale.y);

    //                float maxDistance = colliderA.collisionBuffer + (ComputeLength(a) + ComputeLength(b)) * 0.5f;

    //                if (ComputeLength(pos_diff) <= maxDistance)
    //                {
    //                    // narrow phase Collision check
    //                    if (CheckCollision(colliderA, colliderB, physicsA, physicsB))
    //                    {
    //                        // Mark both objects as colliding
    //                        colliderA.SetColliding(true);
    //                        colliderB.SetColliding(true);

    //                        // Store collision pair for processing
    //                        collisionPairs.emplace_back(objectA, objectB);
    //                    }
    //                }
    //            }
    //        }
    //    }

    //}

    // process and resolve the detected collisions
    //void CollisionSystem::ProcessCollisions()
    //{

    //    // references to the collision and physics component pools
    //    auto& collisionPool = COMPONENT_MANAGER.GetComponentPool<CollisionComponent>();
    //    auto& physicsPool   = COMPONENT_MANAGER.GetComponentPool<PhysicsComponent>();

    //    // iterating all ACTIVE collision components
    //    for (const auto& pair : collisionPairs)
    //    {
    //        // check if either object have an ACTIVE physics component
    //        if (!physicsPool.IsObjectActive(pair.objectAIndex) ||
    //            !physicsPool.IsObjectActive(pair.objectBIndex)) continue;

    //        CollisionComponent& colliderA = collisionPool.GetObjectReference(pair.objectAIndex);
    //        CollisionComponent& colliderB = collisionPool.GetObjectReference(pair.objectBIndex);
    //        PhysicsComponent& physicsA    = physicsPool.GetObjectReference(pair.objectAIndex);
    //        PhysicsComponent& physicsB    = physicsPool.GetObjectReference(pair.objectBIndex);

    //        // check for static objects
    //        if (colliderA.CheckStaticCollision(colliderB) || colliderB.CheckStaticCollision(colliderA)) { continue; }

    //        // Resolve the dynamic collision
    //        ResolveCollision(colliderA, colliderB, physicsA, physicsB);
    //    }

    //    // clear collision pairs
    //    collisionPairs.clear();
    //}

    // check for collision present
    bool CollisionSystem::CheckCollision(const CollisionComponent& collider1, const CollisionComponent& collider2,
        const PhysicsComponent& physics1, const PhysicsComponent& physics2)
    {
        float firstTimeOfCollision = 0.f;

        // Use pre-calculated AABBs stored in collision components
        return CheckAABBCollision(collider1.GetAABB(), physics1.velocity * FIXED_DELTA_TIME,
            collider2.GetAABB(), physics2.velocity * FIXED_DELTA_TIME,
            firstTimeOfCollision);
    }

    //as of now resolves penetration for AABB-AABB case only
    void CollisionSystem::ResolvePenetration(
        CollisionComponent& collider1,
        CollisionComponent& collider2,
        PhysicsComponent& physics1,
        PhysicsComponent& physics2)
    {
        // Calculate the half extents of the AABBs
        Vector2D halfExtents1 = (collider1.GetAABB().max - collider1.GetAABB().min) * 0.5f;
        Vector2D halfExtents2 = (collider2.GetAABB().max - collider2.GetAABB().min) * 0.5f;

        // Calculate the difference between the positions of the colliders
        Vector2D difference = collider2.position - collider1.position;

        // Calculate overlap along the x and y axes
        float overlapX = halfExtents1.x + halfExtents2.x - std::abs(difference.x);
        float overlapY = halfExtents1.y + halfExtents2.y - std::abs(difference.y);

        // If there's an overlap on both axes, resolve penetration
        if (overlapX > 0 && overlapY > 0)
        {
            // Choose the axis with the smaller overlap for resolution
            float minOverlap = std::min(overlapX, overlapY);
            Vector2D penetrationResolution;

            // Resolve based on axis of minimum overlap
            if (overlapX < overlapY)
            {
                penetrationResolution = Vector2D((difference.x < 0 ? -1 : 1) * overlapX, 0);
            }
            else
            {
                penetrationResolution = Vector2D(0, (difference.y < 0 ? -1 : 1) * overlapY);
            }

            const float penetrationThreshold = 0.01f; // Small enough to be negligible
            if (minOverlap < penetrationThreshold) return;

            // Scale resolution by frame time for position adjustment
            Vector2D scaledResolution = penetrationResolution * (1.0f / FIXED_DELTA_TIME);

            // Apply penetration resolution and adjust velocities
            if (!collider1.isStatic)
            {
                collider1.position -= scaledResolution * 0.5f;
                float speed = ComputeLength(physics1.velocity);
                physics1.velocity -= penetrationResolution * (1.0f / FIXED_DELTA_TIME);
                physics1.velocity = NormalizeVector(physics1.velocity);
                physics1.velocity *= speed;
            }

            if (!collider2.isStatic)
            {
                collider2.position += scaledResolution * 0.5f;
                float speed = ComputeLength(physics2.velocity);
                physics2.velocity += penetrationResolution * (1.0f / FIXED_DELTA_TIME);
                physics2.velocity = NormalizeVector(physics2.velocity);
                physics2.velocity *= speed;
            }
        }
    }

    void CollisionSystem::ResolveReflection(CollisionComponent& collider1, CollisionComponent& collider2,
        PhysicsComponent& physics1, PhysicsComponent& physics2)
    {
        if (collider1.isStatic == false && collider2.isStatic == false &&
            collider1.enableReflection == true && collider2.enableReflection == true)
        {
            return;
        }

        // calculate the normal vector of the collision
        Vector2D collisionNormal = collider2.position - collider1.position;

        // check if the collision normal is a zero vector
        if (collisionNormal.x == 0 && collisionNormal.y == 0)
        {
            collisionNormal = Vector2D(1, 0);
        }
        else
        {
            NormalizeVector(collisionNormal, collisionNormal);
        }

        // Calculate relative velocity
        Vector2D relativeVelocity = physics2.velocity - physics1.velocity;

        // Calculate velocity along the normal direction
        float velocityAlongNormal = ComputeDotProduct(relativeVelocity, collisionNormal);

        // If objects are separating, no collision response is needed
        if (velocityAlongNormal > 0) return;

        // Define the coefficient of restitution (elasticity of collision)
        float restitution = 0.8f; // Adjust this based on your simulation

        // Calculate impulse scalar
        const float maxImpulse = 100.0f;
        const float maxVelocity = 100.0f;
        const float minMass = 0.1f;

        float invMass1 = (collider1.isStatic ? 0.0f : 1.0f) / (physics1.mass > 0.0f ? physics1.mass : minMass);
        float invMass2 = (collider2.isStatic ? 0.0f : 1.0f) / (physics2.mass > 0.0f ? physics2.mass : minMass);

        float effectiveMass = invMass1 + invMass2;
        if (effectiveMass <= 0.0f) return;

        float clampedVelocity = std::clamp(velocityAlongNormal, -maxVelocity, maxVelocity);
        float impulseMagnitude = -(1 + restitution) * clampedVelocity / effectiveMass;
        impulseMagnitude = std::clamp(impulseMagnitude, -maxImpulse, maxImpulse);

        // Calculate impulse vector
        Vector2D impulse = collisionNormal * impulseMagnitude;

        // Apply impulse to the objects (only if they are not static)
        if (!collider1.isStatic && collider1.enableReflection)
        {
            physics1.velocity -= impulse / physics1.mass;
        }

        if (!collider2.isStatic && collider2.enableReflection)
        {
            physics2.velocity += impulse / physics2.mass;
        }

        const float dampingFactor = 0.98f;
        physics1.velocity *= dampingFactor;
        physics2.velocity *= dampingFactor;

        const float velocityThreshold = 0.1f;
        if (ComputeLength(physics1.velocity) < velocityThreshold)
        {
            physics1.velocity = Vector2D(0, 0);
        }

        if (ComputeLength(physics2.velocity) < velocityThreshold)
        {
            physics2.velocity = Vector2D(0, 0);
        }
    }

    bool CollisionSystem::IsInRange(const CollisionComponent& collider1,
        const CollisionComponent& collider2, float bufferDistance)
    {
        Vector2D posDiff = collider2.position - collider1.position;

        Vector2D size1 = Vector2D(collider1.size.x * fabs(collider1.scale.x), collider1.size.y * fabs(collider1.scale.y));
        Vector2D size2 = Vector2D(collider2.size.x * fabs(collider2.scale.x), collider2.size.y * fabs(collider2.scale.y));

        float maxDistance = bufferDistance + (ComputeLength(size1) + ComputeLength(size2)) * 0.5f;

        return ComputeLength(posDiff) <= maxDistance;
    }

} //end of namespace Engine