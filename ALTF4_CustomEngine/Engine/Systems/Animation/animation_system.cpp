/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       animation_system.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function definitions for animation to handle all processing of
            animations within the game.
\log        15/10/24 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "animation_system.hpp"

// Access system services
#include "../system_services.hpp"

// Access timer system
#include "../Timer/timer_system.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine {

    void AnimationSystem::Initialise()
    {
        // Register the AnimationComponent with the ComponentManager
        //    - allows interaction between AnimationSystem and AnimationComponent
        COMPONENT_MANAGER.RegisterComponent<AnimationComponent>("AnimationComponent");
    }

    void AnimationSystem::Update()
    {
        float deltaTime = DELTA_TIME_EXPLICIT;

        auto& componentPool = COMPONENT_MANAGER.GetComponentPool<AnimationComponent>();

        // Update all active animations
        for (size_t index : componentPool.GetAllActiveObjectIndexes())
        {
            AnimationComponent& component = componentPool.GetObjectReference(index);
            if (component.isActive)
            {
                UpdateAnimation(component, deltaTime);
            }
        }

        //CleanupInactiveAnimations();
    }

    void AnimationSystem::Terminate()
    {
        //animations_.clear();
    }

    void AnimationSystem::UpdateAnimation(AnimationComponent& animation, float deltaTime)
    {
        if (!animation.isActive) return;

        // Update elapsed time
        animation.elapsedTime += deltaTime;

        float frameDuration = animation.GetFrameDuration();
        std::string currentTexture = animation.GetCurrentTextureName();

        // Calculate new frame based on elapsed time
        size_t newFrame = static_cast<size_t>(animation.elapsedTime / frameDuration);
        UNREFERENCED_PARAMETER(newFrame);
        const SpriteFrame& currentFrameData = animation.GetCurrentFrame();

        // Check if we need to advance to next frame
        if (animation.elapsedTime >= animation.GetTotalDuration()) {
            if (animation.isLooping) {
                // Loop back to start
                animation.elapsedTime = fmod(animation.elapsedTime, animation.GetTotalDuration());
                animation.Reset();
            }
            else {
                // End animation
                animation.isActive = false;

                auto endCallback = animation.GetEndCallback();
                if (endCallback) {
                    endCallback();
                }
            }
        }

        // Update frame if changed
        auto updateCallback = animation.GetUpdateCallback();
        if (updateCallback) {
            updateCallback(currentFrameData);
        }
    }

    //void AnimationSystem::RegisterAnimation(AnimationComponent* animation)
    //{
    //    if (animation && std::find(animations_.begin(), animations_.end(), animation) == animations_.end()) {
    //        animations_.push_back(animation);
    //    }
    //}
    //
    //void AnimationSystem::UnregisterAnimation(AnimationComponent* animation)
    //{
    //    auto it = std::remove(animations_.begin(), animations_.end(), animation);
    //    if (it != animations_.end()) {
    //        animations_.erase(it, animations_.end());
    //    }
    //}
    //
    //void AnimationSystem::CleanupInactiveAnimations()
    //{
    //    animations_.erase(
    //        std::remove_if(animations_.begin(), animations_.end(),
    //            [](const AnimationComponent* animation) { return animation == nullptr; }),
    //        animations_.end());
    //}
    //
    //size_t AnimationSystem::GetActiveAnimationCount() const
    //{
    //    return std::count_if(animations_.begin(), animations_.end(),
    //        [](const AnimationComponent* animation) {
    //            return animation && animation->isActive;
    //        });
    //}

} // namespace Engine

