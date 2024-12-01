/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       animation_manager.hpp
\author     Lim Jun Kiat (junkiat.lim@digipen.edu)
\brief      This file includes function declarations for animation to manage all processing of
            animations within the game.
\log        15/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __ANIMATION_MANAGER__ 
#define __ANIMATION_MANAGER__ 

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Reference to GLFW Application
#include "../../Window/Application/glfw_application.hpp"

// Reference to Graphics Manager
#include "../Graphics/graphics_manager.hpp"

//===================//
//  DECLARATION
//===================//
namespace Engine
{
    // Manages animations in the system
    class AnimationManager {
    public:
        using AnimationName = std::string; // Alias for animation name type

        // Constructor to initialize the AnimationManager with required dependencies
        AnimationManager(GraphicsManager& graphicsManager_, AssetManager& assetManager_);

        // Adds an animation from a sprite sheet with specified parameters
        void AddAnimationFromSprite(
            const std::string& animationName,
            GLuint textureID,
            int row,
            int column,
            std::vector<int>& indices
        );

        // Represents an individual animation with its properties
        struct Animation {
            Animation() {}; // Default constructor
            Animation(int row_, int column_) // Constructor to initialize animation with row and column
                : row(row_), column(column_), currentIndex(0) {}

            std::vector<AnimationName> animationName; // Names of animations
            size_t currentIndex; // Current frame index
            int row; // Row in the sprite sheet
            int column; // Column in the sprite sheet
            size_t totalFrame; // Total number of frames
        };

        // Loads all animations created in Assets/Animation into the system
        void LoadAnimation(); 

        // Clears all loaded animations
        void Clear(); 

        // Directory for animation assets
        static inline std::string const animationFileDirectory = "Assets/Animation/";

        // Maps animation names to animations
        std::unordered_map<AnimationName, Animation> animationMap; 
        // Reference to the graphics manager
        GraphicsManager& graphicsManager; 
        // Reference to the asset manager
        AssetManager& assetManager; 
    };
}

#endif // __ANIMATION_MANAGER__