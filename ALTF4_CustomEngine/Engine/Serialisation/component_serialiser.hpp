/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       component_serialiser.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function declarations for the component serialiser class.
			This contains all the serialise and deserialisers for existing components to be used in serialise_manager.
			Also contains the GetData functions to retrieve the data from json files.
\log        01/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __COMPONENT_SERIALISER__ 
#define __COMPONENT_SERIALISER__

//===================//
//  HEADERS
//===================//

// Individual components for ComponentSerialiser
#include "../Systems/Collision/collision_component.hpp"
#include "../Systems/Graphics/color_component.hpp"
#include "../Systems/Graphics/texture_component.hpp"
#include "../Systems/Physics/physics_component.hpp"

//===================//
//  DECLARATION
//===================//
namespace Engine
{
	class ComponentSerialiser
	{
	public:

		// Serialiser and Deserialiser for PhysicsComponent
		static void Serialise(PhysicsComponent const& component, nlohmann::ordered_json& jsonFile);
		static void Deserialise(PhysicsComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser and Deserialiser for TransformComponent
		static void Serialise(TransformComponent const& component, nlohmann::ordered_json& jsonFile);
		static void Deserialise(TransformComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser and Deserialiser for TextureComponent
		static void Serialise(TextureComponent const& component, nlohmann::ordered_json& jsonFile);
		static void Deserialise(TextureComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser and Deserialiser for CollisionComponent
		static void Serialise(CollisionComponent const& component, nlohmann::ordered_json& jsonFile);
		static void Deserialise(CollisionComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser and Deserialiser for ColorComponent
		static void Serialise(ColorComponent const& component, nlohmann::ordered_json& jsonFile);
		static void Deserialise(ColorComponent& component, nlohmann::ordered_json const& jsonFile);

		// Get data from the json file by key. If key is missing, default value is used.
		template<typename T>
		static T GetData(nlohmann::json const& jsonFile, std::string const& key, T defaultValue);

		// Get data from the json file by key and array index. If key is missing or array index is out of range, 
		// default value is used.
		template<typename T>
		static T GetArrayData(nlohmann::json const& jsonFile, std::string const& key, size_t index, T defaultValue);
	};

	//===================//
	//  DEFINITIONS
	//===================//

	// Gets data from the json file by key. If key is missing, default value is used.
	template<typename T>
	T ComponentSerialiser::GetData(nlohmann::json const& jsonFile, std::string const& key, T defaultValue) {
		return jsonFile.contains(key) ? jsonFile[key].get<T>() : defaultValue;
	}

	// Get data from the json file by key and array index. If key is missing or array index is out of range, 
	// default value is used.
	template<typename T>
	T ComponentSerialiser::GetArrayData(nlohmann::json const& jsonFile, std::string const& key, size_t index, T defaultValue)
	{
		if (jsonFile.contains(key) && jsonFile[key].is_array() && index < jsonFile[key].size())
		{
			return jsonFile[key][index].get<T>();
		}

		return defaultValue;
	}
}
#endif// __COMPONENT_SERIALISER__