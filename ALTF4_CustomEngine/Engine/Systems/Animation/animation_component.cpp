/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       animation_component.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function defintiion for animation to handle all data of
            animations within the game.
\log        15/10/24 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "animation_component.hpp"

// Access system services
#include "../system_services.hpp"

//===================//
//  DEFINITIONS
//===================//

namespace Engine
{

    void AnimationComponent::AddAnimation(const std::string& animName, const std::vector<std::string>& textureNames, float frameDuration, bool isLooping)
    {
        AnimationData animation;
        animation.name = animName;
        animation.isLooping = isLooping;
        animation.totalDuration = 0.0f;

        // create frames based on texture names
        for (const auto& textureName : textureNames)
        {
            Frame frame;
            frame.textureName = textureName;
            frame.duration = frameDuration;
            animation.frames.push_back(frame);
            animation.totalDuration += frameDuration;
        }

        animations_[animName] = std::move(animation);
    }

    void AnimationComponent::PlayAnimation(const std::string& name, bool restart)
    {
        auto it = animations_.find(name);
        if (it == animations_.end())
        {
            THROW_ERROR("Animation not found: " + name);
        }

        if (currentAnimation != name || restart)
        {
            currentAnimation = name;
            currentFrameIndex_ = 0;
            currentTimeFrame_ = 0.0f;
        }

        isActive = true;
    }

    void AnimationComponent::Play()
    {
        setNextAnimationToStop = false;
        isActive = true;
    }

    void AnimationComponent::Pause()
    {
        isActive = false;
    }

    void AnimationComponent::Resume()
    {
        isActive = true;
    }

    void AnimationComponent::Reset()
    {
        currentFrameIndex_ = 0;
        //elapsedTime = 0.0f;
        isActive = false;
    }

    std::string AnimationComponent::GetCurrentTextureName() const
    {
        if (currentAnimation.empty() || 
            animations_.find(currentAnimation) == animations_.end()) { return ""; }

        const auto& animation = animations_.at(currentAnimation);

        if (animation.frames.empty()) { return ""; }

        return animation.frames[currentFrameIndex_].textureName;
    }

    std::string AnimationComponent::GetCurrentAnimationName() const
    {
        return currentAnimation;
    }

    void AnimationComponent::SetEndCallback(const std::function<void()>& callback)
    {
        endCallback_ = callback;
    }

}

