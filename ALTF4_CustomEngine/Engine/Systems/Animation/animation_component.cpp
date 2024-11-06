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

    /*void AnimationComponent::AddAnimation(const std::string& animName, const std::vector<std::string>& textureNames,
        float frameDuration, bool isLooping = true)
    {
        AnimationData animData;
        animData.name = animName;
        animData.isLooping = isLooping;
        animData.totalDuration = 0.0f;

        for (const auto& textureName : textureNames) {
            Frame frame;
            frame.textureName = textureName;
            frame.duration = frameDuration;
            animData.frames.push_back(frame);
            animData.totalDuration += frameDuration;
        }

        animations_[animName] = animData;
    }*/

    /*void AnimationComponent::PlayAnimation(const std::string& name, bool restart)
    {
        auto it = animations_.find(name);
        if (it == animations_.end())
        {
            THROW_ERROR("Animation not found: " + name);
        }

        if (currentAnimation_ != name || restart)
        {
            currentAnimation_ = name;
            currentFrameIndex_ = 0;
            currentTimeFrame_ = 0.0f;
        }

        isActive = true;
    }*/

    void AnimationComponent::AddAnimation(const std::string& animationName, GLuint textureID, const std::string& textureName,
        const std::vector<SpriteSheet>& frames, bool looping)
    {
        AnimationData newAnim;
        newAnim.textureID = textureID;
        newAnim.frames = frames;
        newAnim.isLooping = looping;
        newAnim.textureName = textureName;

        // calculate total duration
        float total = 0.0f;

        for (const auto& frame : frames) {
            total += frame.duration;
        }

        newAnim.totalDuration = total;

        animations_[animationName] = newAnim;
    }

    void AnimationComponent::PlayAnimation(const std::string& animName, bool restart)
    {
        if (animations_.count(animName) == 0)
        {
            THROW_ERROR("Animation not found: " + animName);
        }

        if (restart || currentAnimation_ != animName)
        {
            currentAnimation_ = animName;
            currentFrame_ = 0;
            elapsedTime = 0.0f;
            isActive = true;
        }

        isLooping = animations_.at(animName).isLooping;
    }

    void AnimationComponent::Pause() { isActive = false; }

    void AnimationComponent::Resume() { isActive = true; }

    void AnimationComponent::Reset()
    {
        elapsedTime = 0.0f;
        currentFrame_ = 0;
    }

    std::string AnimationComponent::GetCurrentTextureName() const
    {
        // check if there's a current animation
        if (currentAnimation_.empty() || animations_.empty()) { return ""; }

        return animations_.at(currentAnimation_).textureName;
    }

    const SpriteSheet& AnimationComponent::GetCurrentFrame() const
    {
        return animations_.at(currentAnimation_).frames[currentFrame_];
    }

    GLuint AnimationComponent::GetCurrentTextureID() const
    {
        return animations_.at(currentAnimation_).textureID;
    }

    std::string AnimationComponent::GetCurrentAnimationName() const { return currentAnimation_; }

    void AnimationComponent::SetPlaybackSpeed(float speed) { playbackSpeed = speed; }

    const AnimationData& AnimationComponent::GetAnimation(const std::string& fileName) const
    {
        auto it = animations_.find(fileName);

        if (it != animations_.end()) { return it->second; }

        else { throw std::runtime_error("Animation not found: " + fileName); }
    }

    bool AnimationComponent::HasAnimation(const std::string& fileName) const
    {
        return animations_.find(fileName) != animations_.end();
    }

    void AnimationComponent::SetUpdateCallback(const std::function<void(const SpriteSheet&)>& callback) { updateCallback_ = callback; }

    void AnimationComponent::SetEndCallback(const std::function<void()>& callback) { endCallback_ = callback; }

}
