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

// Reference to Graphics Manager
#include "../Graphics/graphics_manager.hpp"


//===================//
//  DECLARATION
//===================//
namespace Engine
{
	class AnimationManager
	{
	public:
		AnimationManager(GraphicsManager& graphicsManager_) : graphicsManager(graphicsManager_) {}

		void AddAnimationFromSprite
		(
			const std::string& animationName, 
			GLuint textureID,
			int row, 
			int column, 
			std::vector<int>& indices
		);


		std::unordered_map<std::string, std::vector<std::string>> animations;
		GraphicsManager& graphicsManager;
	};

}



#endif // __ANIMATION_MANAGER__

