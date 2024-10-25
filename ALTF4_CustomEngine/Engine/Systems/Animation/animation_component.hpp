/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       animation_component.hpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function declarations for animation to handle all data of
            animations within the game.
\log        15/10/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __ANIMATION_COMPONENT__ 
#define __ANIMATION_COMPONENT__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../../Components/component.hpp"
#include "../Timer/timer_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine 
{
    // a single frame in a sprite sheet
    struct SpriteFrame
    {
        int x;          // x position in sprite sheet
        int y;          // y position in sprite sheet
        int width;      // width of frame
        int height;     // height of frame
    };

    // all data needed for a single animation sequence (spritesheet)
    
    struct AnimationData
    {
        std::string textureName;           // reference to texture in AssetManager
        std::vector<SpriteFrame> frames;   // list of frames in animation
        float frameDuration;               // time each frame should display
        bool isLooping;                    // if animation should loop
    };
    

    // all data needed for a single animation sequence (single texture)
    /*struct AnimationData
    {
        std::vector<std::string> textureNames;    // LIST of texture names for each frame
        float frameDuration;                      // time each frame should display
        bool isLooping;                           // if animation should loop
    };*/

    class AnimationComponent : public Component
    {
    public:

        // Default constructor
        AnimationComponent()
            : frameDuration_(0.1f), totalDuration_(0.0f), elapsedTime(0.0f), currentFrame_(0)
            , isActive(false), isLooping(false) {}

        // Parameterized constructor
        AnimationComponent(const std::string& animName, const AnimationData& data, float frameDuration, bool shouldLoop)
            : frameDuration_(frameDuration), totalDuration_(frameDuration* data.frames.size()),
            elapsedTime(0.0f), currentFrame_(0), isActive(false), isLooping(shouldLoop), currentAnimation_(animName)
        {
            animations_[animName] = data;  // Store the animation data in the map
        }

        // initialize with single animation data
        void Initialize(const std::string& animName, const AnimationData& data);

        // add additional animation to component
        void AddAnimation(const std::string& animName, const AnimationData& data);

        // play the specified animation
        void PlayAnimation(const std::string& animName);

        // play animation from first frame
        void Play();

        // pause animation at current time frame
        void Pause();

        // resume animation from previously left frame
        void Resume();

        // reset animation from beginning
        void Reset();

        // get current frame image
        const SpriteFrame& GetCurrentFrame() const;

        // get current texture name
        std::string GetCurrentTextureName() const;

        // get frame duration
        float GetFrameDuration() const;

        // get total animation duration
        float GetTotalDuration() const;

        // ------- Callbacks -------
        // set UPDATE callback
        void SetUpdateCallback(const std::function<void(const SpriteFrame&)>& callback);

        // set END callback
        void SetEndCallback(const std::function<void()>& callback);

        // get UPDATE callback
        std::function<void(const SpriteFrame&)> GetUpdateCallback() const;

        // get END callback
        std::function<void()> GetEndCallback() const;

        // check if animation exists
        bool HasAnimation(const std::string& animName) const;

        // ------- public variables -------
        float elapsedTime;                                          // elapsed time since animation started
        bool isActive;                                              // whether animation is playing
        bool isLooping;                                             // whether animation loops

    private:

        std::unordered_map<std::string, AnimationData> animations_; // storage for all available animations
        std::string currentAnimation_;                              // current playing animation name
        float frameDuration_;                                       // duration of each frame
        float totalDuration_;                                       // total animation duration
        size_t currentFrame_;                                       // current frame index
        std::function<void(const SpriteFrame&)> updateCallback_;    // callback during updates
        std::function<void()> endCallback_;                         // callback when animation ends

    };

}   // namespace Engine

#endif  // __ANIMATION_COMPONENT__
