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

// Contain the game object manager for the prefab list
#include "../Objects/game_object_manager.hpp"

// Contain the include for the different components
#include "../Serialisation/component_serialiser.hpp"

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
		// Default constructor that initialize the game object manager and component manager
		AssetManager(GameObjectManager& gameObjectManager_, ComponentManager& componentManager_);

		// Load the texture in the Assets/Texture folder
		void LoadTexture();

		// Load the prefab in the current prefab list of the game object manager
		void LoadPrefab();

		class Prefab
		{
		public:
			std::vector<std::shared_ptr<Component>> components;
			TransformComponent transformComponent;
			PhysicsComponent physicsComponent;
			CollisionComponent collisionComponent;
			TextureComponent textureComponent;
			ColorComponent colorComponent;
			LogicComponent logicComponent;

			// The names of the component that the Prefab contains
			std::vector<std::string> componentsName;
		};


		//===================//
		// Data
		//===================//

		// Contains the name of the texture and the GLuint of the texture in OpenGL
		std::unordered_map<std::string, GLuint> textureImageMap;

		// Contains the name of the prefab object and the Prefab object
		std::unordered_map < std::string, Prefab> prefab;

		// Reference to the game object manager
		GameObjectManager& gameObjectManager;

		// Reference to the component manager
		ComponentManager& componentManager;
	};

}









#endif// __ASSET_MANAGER__  