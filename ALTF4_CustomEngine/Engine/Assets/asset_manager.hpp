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

// Individual components for Prefabs
#include "../Systems/Collision/collision_component.hpp"
#include "../Systems/Graphics/color_component.hpp"
#include "../Systems/Graphics/texture_component.hpp"
#include "../Systems/Physics/physics_component.hpp"
#include "../Systems/Logic/logic_component.hpp"
#include "../Systems/Transform/transform_component.hpp"

// GLFW application
#include "../../Window/Application/glfw_application.hpp"

//===================//
//  DECLARATION
//===================//

namespace Engine
{
	struct Prefab
	{
		std::vector<std::string> activeComponents;
		TransformComponent transformComponent;
		PhysicsComponent physicsComponent;
		CollisionComponent collisionComponent;
		TextureComponent textureComponent;
		ColorComponent colorComponent;
		LogicComponent logicComponent;
	};

	class AssetManager
	{
		public:

			//===================//
			// Interface
			//===================//
		
			// Default constructor
			AssetManager();

			// Load the texture in the Assets/Texture folder
			void LoadTexture();

			std::string GenerateUniquePrefabName();

			void RegisterPrefab(std::string const& name, Prefab const& prefab);

			// Returns true if prefab with that name is registered in the asset manager.
			bool IsPrefabRegistered(std::string const& name);

			Prefab const& GetPrefab(std::string const& name) const;

			bool DeletePrefab(std::string const& name);

			bool RenamePrefab(std::string const& oldName, std::string const& newName);

			std::vector<std::string> GetPrefabNames() const;

			std::unordered_map<std::string, GLuint> const& GetTextureImageMap() const { return textureImageMap_; }
		private:
			//===================//
			// Data
			//===================//

			// Contains the name of the texture and the GLuint of the texture in OpenGL
			std::unordered_map<std::string, GLuint> textureImageMap_;

			// Contains the name of the prefab object and the Prefab object
			std::unordered_map<std::string, Prefab> prefabMap_;
	};

}









#endif// __ASSET_MANAGER__  