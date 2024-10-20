/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		asset_manager.hpp
@author  	junkiat.lim@digipen.edu
@brief    	This file contains the declaration for the asset manager. It will contain the
			data for texture, audio, prefabs, level loaded etc.
@log		17/10/2024 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __ASSET_MANAGER__ 
#define __ASSET_MANAGER__ 

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include "../Objects/game_object_manager.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	class AssetManager
	{
	public:

		//===================//
		// Interface
		//===================//
		AssetManager(GameObjectManager& gameObjectManager);


		void LoadTexture();
		void LoadPrefab(GameObjectManager& gameObjectManager);

		class Prefab
		{
		public:
			std::vector<std::shared_ptr<Component>> components;
		};


		//===================//
		// Data
		//===================//
		std::unordered_map<std::string, GLuint> textureImageMap;
		std::unordered_map < std::string, Prefab> prefab;
	};

}









#endif// __ASSET_MANAGER__  