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
		std::vector<int>& indices,
        void (*initTextureModel)
            (
                std::string textureName,
                GLuint textureID,
                Vector2D const& uvBottomLeft,
                Vector2D const& uvTopRight
            )
	)
	{
        for (int index : indices) 
        {
            int x = index % row; // Determine x coordinate
            int y = index / row; // Determine y coordinate

            float frameWidth = 1.0f / row;
            float frameHeight = 1.0f / column;

            // Calculate UV coordinates for the current frame
            Vector2D uvBottomLeft(x * frameWidth, y * frameHeight);
            Vector2D uvTopRight((x + 1) * frameWidth, (y + 1) * frameHeight);

            initTextureModel
            (
                animationName + "_" + std::to_string(index), 
                textureID, 
                uvBottomLeft, 
                uvTopRight
            );
        }

	}
}
