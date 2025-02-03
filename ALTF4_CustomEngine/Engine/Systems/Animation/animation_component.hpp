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

// Other headers
#include "../../Components/component.hpp"
#include "../Timer/timer_component.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Editor
{
    class GameEditor; // forward declaration
}

namespace Engine 
{

    struct Frame
    {
        std::string textureName;                // texture name for current frame
        float duration;                         // duration for current frame
    };

    struct AnimationData
    {
        std::string name;                       // name of animation sequence
        std::vector<Frame> frames;              // frames in animation
        bool isLooping;                         // if animation should loop
        float totalDuration;                    // total duration of all frames
    };

    class AnimationComponent : public Component
    {
    public:

        // Default constructor
        AnimationComponent()
            : currentFrameIndex_(0), currentTimeFrame_(0.0f), isActive(false), currentAnimation(""), layer(0), setNextAnimationToStop(false) {}

        // Add a new animation sequence
        void AddAnimation(const std::string& animName, const std::vector<std::string>& textureNames,
            float frameDuration, bool isLooping = true);

        // Play named animation
        void PlayAnimation(const std::string& animName, bool restart = true);

        // play animation from first frame
        void Play();

        // pause animation at current time frame
        void Pause();

        // resume animation from previously left frame
        void Resume();

        // reset animation from beginning
        void Reset();

        // get current frame texture name
        std::string GetCurrentTextureName() const;

        // get current animation name
        std::string GetCurrentAnimationName() const;

        // ------- Callbacks -------

        // set callback for when animation ends
        void SetEndCallback(const std::function<void()>& callback);

        // ------- public variables -------
        //float elapsedTime;                                            // elapsed time since animation started
        bool isActive;                                                  // whether animation is playing
        //bool isLooping;                                               // whether animation loops
       
        int layer;                                                      // Layer

        std::string currentAnimation;                                   // Current playing animation
        bool setNextAnimationToStop;                                    // Flag to stop at the next animation
        bool enablePostProcessing = false;                              // Flag to post process image
        bool enableLighting = false;                                    // Flag to add lighting effects to image

    private:

        std::unordered_map<std::string, AnimationData> animations_;     // storage for all available animations
        
        std::string cachedAnimation_;                                   // Cache to check if animation has been changed
        size_t currentFrameIndex_;                                      // Current frame index
        float currentTimeFrame_;                                        // Time spent in current frame
        std::function<void()> endCallback_;                             // Callback when animation ends

        friend class AnimationSystem;                                   // system access to private members
        friend class ComponentSerialiser;                               // serializer access to private members
    };

}   // namespace Engine

#endif  // __ANIMATION_COMPONENT__
