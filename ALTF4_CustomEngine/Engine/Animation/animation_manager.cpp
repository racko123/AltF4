/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		animation_manager.cpp
@author  	
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "animation_manager.hpp"


//===================//
//  DEFINITION
//===================//
namespace Engine
{
	void AnimationManager::AddAnimationFromSprite
	(
		const std::string& animationName,
		GLuint textureID,
		int row,
		int column,
		std::vector<int>& indices
	)
	{
        std::vector<std::string> anims;
        int count = 1;
        for (int index : indices) 
        {
            int x = index % row; // Determine x coordinate
            int y = index / row; // Determine y coordinate

            float frameWidth = 1.0f / row;
            float frameHeight = 1.0f / column;

            // Calculate UV coordinates for the current frame
            Vector2D uvBottomLeft(x * frameWidth, y * frameHeight);
            Vector2D uvTopRight((x + 1) * frameWidth, (y + 1) * frameHeight);
            std::string animationFrameName = animationName + "_" + std::to_string(count++);
            anims.push_back(animationFrameName);
            graphicsManager.InitialiseTextureModel(animationFrameName, textureID, uvBottomLeft, uvTopRight);
        }
        animations[animationName] = anims;

	}
}
