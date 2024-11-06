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

// Access texture loader
#include "../../Assets/texture_loader.hpp"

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

        // time elapsed since last frame
        float deltaTime = DELTA_TIME_EXPLICIT;

        // reference to all animation components in game
        auto& componentPool = COMPONENT_MANAGER.GetComponentPool<AnimationComponent>();
        auto& textures = services_.GetAssetManager().GetAllTextures();

        // update each active animation component
        for (size_t index : componentPool.GetAllActiveObjectIndexes())
        {
            AnimationComponent& component = componentPool.GetObjectReference(index);
            UpdateAnimation(component, deltaTime);
        }
    }

    void AnimationSystem::Terminate() {}

    void AnimationSystem::UpdateAnimation(AnimationComponent& component, float deltaTime)
    {
        //test
        //std::cout << "testing animation file: " << component.GetCurrentAnimationName() << std::endl;

        // skip if animation is NOT active
        if (!component.isActive || component.currentAnimation_.empty()) { return; }

        // get current animation data
        const auto& animation = component.animations_.at(component.currentAnimation_);
        if (animation.frames.empty()) { return; }

        // update time based on playback speed
        component.elapsedTime += deltaTime * component.playbackSpeed;

        // calculate the current time position within the animation's cycle.
        // 'fmod' used here to wrap elapsedTime within total duration
        float timeInCycle = fmod(component.elapsedTime, animation.totalDuration);

        // calculate current frame based on elapsed time
        float timeAccumulator = 0.0f;
        size_t newFrame = component.currentFrame_;

        // check correct frame based on elapsed time
        for (size_t i = 0; i < animation.frames.size(); ++i)
        {
            timeAccumulator += animation.frames[i].duration;

            // check if current time within cycle <= accumulated time
            if (timeInCycle <= timeAccumulator)
            {
                newFrame = i;
                break;
            }
        }

        // update frame and call update callback if frame changed
        if (newFrame != component.currentFrame_)
        {
            component.currentFrame_ = newFrame;
            if (component.updateCallback_) { component.updateCallback_(component.GetCurrentFrame()); }
        }

        // if the animation has reached the end (elapsed time >= total duration)
        if (component.elapsedTime >= animation.totalDuration && !component.isLooping)
        {
            // stop the animation
            component.isActive = false;

            // call end callback to signal animation completion
            if (component.endCallback_) { component.endCallback_(); }
        }

    }

} // namespace Engine

