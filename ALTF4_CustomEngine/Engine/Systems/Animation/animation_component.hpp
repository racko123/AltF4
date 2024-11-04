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

    struct SpriteSheet
    {
        int x;                                  // x position in sprite sheet
        int y;                                  // y position in sprite sheet
        int width;                              // width of frame
        int height;                             // height of frame
        float duration;                         // duration of frame
    };

    struct AnimationData
    {
        std::string textureName;                // name of texture
        std::string textureFile;                // texture file path
        GLuint textureID;                       // OpenGL texture ID
        std::vector<SpriteSheet> frames;        // frames in animation
        bool isLooping;                         // if animation should loop
        float totalDuration;                    // total duration of all frames
    };

    class AnimationComponent : public Component
    {
    public:

        // Default constructor
        AnimationComponent()
            : currentFrame_(0), elapsedTime(0.0f), isActive(false), isLooping(false)
            , layer(0), playbackSpeed(1.0f) {}

        // Add a new animation sequence (spritesheet)
        void AddAnimation(const std::string& animationName, GLuint textureID, const std::string& textureName,
            const std::vector<SpriteSheet>& frames, bool looping);

        // play the specified animation
        void PlayAnimation(const std::string& animName, bool restart = false);

        // pause animation at current time frame
        void Pause();

        // resume animation from previously left frame
        void Resume();

        // reset animation from beginning
        void Reset();

        // get current frame texture name
        std::string GetCurrentTextureName() const;

        // get current frame of spritesheet
        const SpriteSheet& GetCurrentFrame() const;

        // get current textureID
        GLuint GetCurrentTextureID() const;

        // get current animation name
        std::string GetCurrentAnimationName() const;

        // set playback speed of animation
        void SetPlaybackSpeed(float speed);

        const AnimationData& GetAnimation(const std::string& fileName) const;

        bool HasAnimation(const std::string& fileName) const;

        // ------- Callbacks -------

        // set callback for during animation updates
        void SetUpdateCallback(const std::function<void(const SpriteSheet&)>& callback);

        // set callback for when animation ends
        void SetEndCallback(const std::function<void()>& callback);

        // ------- public variables -------
        float elapsedTime;                                          // elapsed time since animation started
        bool isActive;                                              // whether animation is playing
        bool isLooping;                                             // whether animation loops
        float playbackSpeed;                                        // speed multiplier for animation
        int layer;                                                  // Layer

    private:

        std::unordered_map<std::string, AnimationData> animations_; // storage for all available animations
        std::string currentAnimation_;                              // current animation name
        size_t currentFrame_;                                       // current frame indexthe

        // ------- Callbacks -------
        std::function<void(const SpriteSheet&)> updateCallback_;    // callback during updates
        std::function<void()> endCallback_;                         // callback when animation ends

        friend class AnimationSystem;                               // system access to private members
        friend class ComponentSerialiser;                           // serializer access to private members

    };

}   // namespace Engine

#endif  // __ANIMATION_COMPONENT__

