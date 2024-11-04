/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		animation_manager.hpp
@author  	
*/
//========================================================================================//

// Header Guard
#ifndef __ANIMATION_MANAGER__ 
#define __ANIMATION_MANAGER__ 


// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

// Reference to GLFW Application
#include "../../Window/Application/glfw_application.hpp"

//===================//
//  DECLARATION
//===================//
namespace Engine
{
	class AnimationManager
	{
	public:
		AnimationManager() {}

		void AddAnimationFromSprite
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
		);
	};

}



#endif // __ANIMATION_MANAGER__

