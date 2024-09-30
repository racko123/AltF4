/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		system_manager.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the SystemManager class, which is
			responsible for managing the lifecycle of systems within the engine.
\log		11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __SERIALISE_MANAGER__ 
#define __SERIALISE_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"
#include "../Objects/game_object_manager.hpp"
#include"../Components/component_manager.hpp"

// Individual components for Prefab
#include "../Systems/Collision/collision_component.hpp"
#include "../Systems/Graphics/color_component.hpp"
#include "../Systems/Graphics/texture_component.hpp"
#include "../Systems/Physics/physics_component.hpp"

//===================//
//  DECLARATION
//===================//
namespace Engine
{
	class SerialiseManager
	{
	public:
		void Serialise(GameObjectManager& manager);
		void Deserialise(GameObjectManager& manager, std::string const& path);
	private:

	};

	struct PrefabData {
		std::string name;
		CollisionComponent collision;
		ColorComponent color;
		TransformComponent transform;
		TextureComponent texture;
		PhysicsComponent physics;
	};
	void InitialisePrefab(PrefabData& p, GameObjectManager& manager, GameObject obj, nlohmann::ordered_json& array);
}

#endif __SERIALISE_MANAGER__