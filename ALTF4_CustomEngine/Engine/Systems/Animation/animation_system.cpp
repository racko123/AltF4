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
        if (SCRIPT_MANAGER.isInGameStatePaused) return;

        float deltaTime = FIXED_DELTA_TIME;
        auto& componentPool = COMPONENT_MANAGER.GetComponentPool<AnimationComponent>();

        for (int x = 0; x < Window::GLFWApplication::fixedTimeSteps; ++x)
        {
            for (size_t index : componentPool.GetAllActiveObjectIndexes())
            {
                AnimationComponent& component = componentPool.GetObjectReference(index);

                // skip if animation not active
                if (!component.isActive || component.currentAnimation.empty() ||
                    component.animations_.find(component.currentAnimation) == component.animations_.end())
                {
                    continue;
                }

                const auto& animation = component.animations_[component.currentAnimation];
                if (animation.frames.empty())
                {
                    continue;
                }

                if (component.cachedAnimation_ != component.currentAnimation)
                {
                    component.cachedAnimation_ = component.currentAnimation;
                    component.currentFrameIndex_ = 0;
                }

                // update animation time
                component.currentTimeFrame_ += deltaTime;

                // check if need to advance to next frame
                bool frameChanged = false;

                while (component.currentTimeFrame_ >= animation.frames[component.currentFrameIndex_].duration)
                {
                    component.currentTimeFrame_ -= animation.frames[component.currentFrameIndex_].duration;
                    if (component.currentFrameIndex_ <= animation.frames.size() - 1) component.currentFrameIndex_++;
                    frameChanged = true;

                    if (component.currentFrameIndex_ >= animation.frames.size())
                    {
                        if (animation.isLooping && component.setNextAnimationToStop == false)
                        {
                            component.currentFrameIndex_ = 0;
                        }
                        else
                        {
                            component.currentFrameIndex_ = animation.frames.size() - 1;
                            component.isActive = false;

                            if (component.endCallback_) { component.endCallback_(); }

                            break;
                        }
                    }
                }
            }
        }
    }

    void AnimationSystem::Terminate() {}

} // namespace Engine

