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
		using AnimationName = std::string;

		AnimationManager(GraphicsManager& graphicsManager_, AssetManager& assetManager_); 

		void AddAnimationFromSprite
		(
			const std::string& animationName, 
			GLuint textureID,
			int row, 
			int column, 
			std::vector<int>& indices
		);

		struct Animation
		{
			Animation() {};
			Animation(int row_, int column_)
				: row(row_), column(column_), currentIndex(0) {}
			std::vector<AnimationName> animationName;
			size_t currentIndex;
			int row;
			int column;
			size_t totalFrame;
		};

		void LoadAnimation();
		void Clear();

		static inline std::string const animationFileDirectory = "Assets/Animation/";
		std::unordered_map<AnimationName, Animation> animationMap;
		GraphicsManager& graphicsManager;
		AssetManager& assetManager;
	};

}



#endif // __ANIMATION_MANAGER__

