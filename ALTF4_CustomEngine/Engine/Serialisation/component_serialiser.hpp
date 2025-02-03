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
#include "../Systems/Graphics/text_component.hpp"
#include "../Systems/Physics/physics_component.hpp"
#include "../Systems/Logic/logic_component.hpp"
#include "../Systems/Logic/data_component.hpp"
#include "../Systems/Transform/transform_component.hpp"
#include "../Systems/Camera/camera_component.hpp"
#include "../Systems/Animation/animation_component.hpp"
#include "../Systems/Audio/audio_component.hpp"
#include "../Systems/Physics/forces_component.hpp"
#include "../Systems/Timer/timer_component.hpp"
#include "../Systems/AI/ai_component.hpp"
#include "../Systems/Graphics/particle_component.hpp"
#include "../Systems/Graphics/light_component.hpp"

//===================//
//  DECLARATION
//===================//
namespace Engine
{
	class ComponentSerialiser
	{
	public:

		// Serialiser for PhysicsComponent
		static void Serialise(PhysicsComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for PhysicsComponent
		static void Deserialise(PhysicsComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for TransformComponent
		static void Serialise(TransformComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for TransformComponent
		static void Deserialise(TransformComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for TextureComponent
		static void Serialise(TextureComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for TextureComponent
		static void Deserialise(TextureComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for ParticleComponent
		static void Serialise(ParticleComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for ParticleCompoment
		static void Deserialise(ParticleComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for LightComponent
		static void Serialise(LightComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for ParticleCompoment
		static void Deserialise(LightComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for CollisionComponent
		static void Serialise(CollisionComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for CollisionComponent
		static void Deserialise(CollisionComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for ColorComponent
		static void Serialise(ColorComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for ColorComponent
		static void Deserialise(ColorComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for LogicComponent
		static void Serialise(LogicComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for LogicComponent
		static void Deserialise(LogicComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for CameraComponent
		static void Serialise(CameraComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for CameraComponent
		static void Deserialise(CameraComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for AudioComponent
		static void Serialise(AudioComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for AudioComponent
		static void Deserialise(AudioComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for AnimationComponent
		static void Serialise(AnimationComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for AnimationComponent
		static void Deserialise(AnimationComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for TimerComponent
		static void Serialise(TimerComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for TimerComponent
		static void Deserialise(TimerComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for ForcesComponent
		static void Serialise(ForcesComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for ForcesComponent
		static void Deserialise(ForcesComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for ForcesComponent
		static void Serialise(TextComponent const& component, nlohmann::ordered_json& jsonFile);

		// Deserialiser for ForcesComponent
		static void Deserialise(TextComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for DataComponent
		static void Serialise(DataComponent const& component, nlohmann::ordered_json& jsonFile);

		// Serialiser for DataComponent
		static void Deserialise(DataComponent& component, nlohmann::ordered_json const& jsonFile);

		// Serialiser for AIComponent
		static void Serialise(AIComponent const& component, nlohmann::ordered_json& jsonFile);

		// Serialiser for AIComponent
		static void Deserialise(AIComponent& component, nlohmann::ordered_json const& jsonFile);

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