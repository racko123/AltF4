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
    void AnimationComponent::Initialize(const std::string& animName, const AnimationData& data)
    {
        if (data.frames.empty()) return;

        // store animation data
        animations_[animName] = data;

        // set initial values
        currentAnimation_ = animName;
        frameDuration_ = data.frameDuration;
        totalDuration_ = data.frameDuration * data.frames.size();

        // reset animation state
        currentFrame_ = 0;
        elapsedTime = 0.0f;
        isLooping = data.isLooping;

    }

    void AnimationComponent::AddAnimation(const std::string& animName, const AnimationData& data)
    {
        // add new animation to the map
        animations_[animName] = data;
    }

    void AnimationComponent::PlayAnimation(const std::string& animName)
    {
        // Check if animation exists
        auto it = animations_.find(animName);
        if (it != animations_.end()) {
            // Switch to new animation
            currentAnimation_ = animName;
            const auto& data = it->second;

            // Update timing data
            frameDuration_ = data.frameDuration;
            totalDuration_ = data.frameDuration * data.frames.size();

            // Reset state for new animation
            currentFrame_ = 0;
            elapsedTime = 0.0f;
            isLooping = data.isLooping;
            isActive = true;
        }
    }

    void AnimationComponent::Play()
    {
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
        currentFrame_ = 0;
        elapsedTime = 0.0f;
        isActive = false;
    }

    const SpriteFrame& AnimationComponent::GetCurrentFrame() const
    {
        const auto& currentAnim = animations_.at(currentAnimation_);
        return currentAnim.frames[currentFrame_];
    }

    std::string AnimationComponent::GetCurrentTextureName() const
    {
        const auto& currentAnim = animations_.at(currentAnimation_);
        return currentAnim.textureName;
    }

    float AnimationComponent::GetFrameDuration() const { return frameDuration_; }

    float AnimationComponent::GetTotalDuration() const { return totalDuration_; }

    void AnimationComponent::SetUpdateCallback(const std::function<void(const SpriteFrame&)>& callback)
    {
        updateCallback_ = callback;
    }

    void AnimationComponent::SetEndCallback(const std::function<void()>& callback)
    {
        endCallback_ = callback;
    }

    std::function<void(const SpriteFrame&)> AnimationComponent::GetUpdateCallback() const { return updateCallback_; }

    std::function<void()> AnimationComponent::GetEndCallback() const { return endCallback_; }

    bool AnimationComponent::HasAnimation(const std::string& animName) const {
        return animations_.find(animName) != animations_.end();
    }

}

