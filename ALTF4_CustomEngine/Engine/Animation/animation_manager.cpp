/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       animation_manager.cpp
\author		Lim Jun Kiat (junkiat.lim@digipen.edu)
\brief      This file includes function definitions for animation to manage all processing of
			animations within the game.
\log        15/10/24 - Created file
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
    AnimationManager::AnimationManager(GraphicsManager& graphicsManager_, AssetManager& assetManager_) 
		: graphicsManager(graphicsManager_), assetManager(assetManager_)
    {}


    void AnimationManager::LoadAnimation()
    {
		for (const auto& entry : std::filesystem::directory_iterator(animationFileDirectory))
		{
			std::ifstream file(entry.path());

			if (!file.is_open())
			{
				THROW_ERROR("Unable to open Input File: " + entry.path().string());
			}

			nlohmann::ordered_json jsonFile;
			file >> jsonFile;
			file.close();

			std::string animationName;
			std::string spriteSheetFileName;
			int row = 0;
			int column = 0;
			std::vector<int> indices;

			if (jsonFile.contains("AnimationName"))
			{
				animationName = jsonFile["AnimationName"].get<std::string>();
			}
			else
			{
				Window::Console::Log("Error! Animation does not contain animation name!");
			}

			if (jsonFile.contains("SpriteSheetFile"))
			{
				spriteSheetFileName = jsonFile["SpriteSheetFile"].get<std::string>();
			}
			else
			{
				Window::Console::Log("Error! Animation does not contain sprite sheet file name!");
			}


			if (jsonFile.contains("Row"))
			{
				row = jsonFile["Row"].get<int>();
			}
			else
			{
				Window::Console::Log("Error! Animation does not contain Row!");
			}

			if (jsonFile.contains("Column"))
			{
				column = jsonFile["Column"].get<int>();
			}
			else
			{
				Window::Console::Log("Error! Animation does not contain Column!");
			}

			if (jsonFile.contains("Indices"))
			{
				indices = jsonFile["Indices"].get<std::vector<int>>();
			}
			else
			{
				Window::Console::Log("Error! Animation does not contain Indices!");
			}
			GLuint spriteSheetTextureID = assetManager.GetTexture(spriteSheetFileName);
			AddAnimationFromSprite(animationName, spriteSheetTextureID, row, column, indices);
		}
    }

	void AnimationManager::Clear()
	{
		animationMap.clear();
	}

	void AnimationManager::AddAnimationFromSprite
	(
		const std::string& animationName,
		GLuint textureID,
		int row,
		int column,
		std::vector<int>& indices
	)
	{
		Animation animation(row, column);
		animation.totalFrame = indices.size();
        int count = 1;
        for (int index : indices) 
        {
			int x = index % column; // Determine x coordinate
            int y = index / column; // Determine y coordinate

            float frameWidth = 1.0f / column;
            float frameHeight = 1.0f / row;

            // Calculate UV coordinates for the current frame
            Vector2D uvBottomLeft(x * frameWidth, 1.0f - (y + 1) * frameHeight);
            Vector2D uvTopRight((x + 1) * frameWidth, 1.0f - y * frameHeight);
            std::string animationFrameName = animationName + std::to_string(count++);
			animation.animationName.push_back(animationFrameName);
            graphicsManager.InitialiseTextureModel(animationFrameName, textureID, uvBottomLeft, uvTopRight);
        }
		animationMap[animationName] = animation;
	}
}
