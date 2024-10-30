/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       component_serialiser.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function definitions for the component serialiser class.
			This contains all the serialise and deserialisers for existing components to be used in serialise_manager.
			Also contains the GetData functions to retrieve the data from json files.
\log        01/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "component_serialiser.hpp"

//===================//
//  DEFINITIONS
//===================//
namespace Engine
{
	// Serialises the data in PhysicsComponent
	void ComponentSerialiser::Serialise(PhysicsComponent const& component, nlohmann::ordered_json& jsonFile) {
		// Places the data in the written container before writing data
		jsonFile["FrictionFactor"] = component.frictionFactor;
		jsonFile["IsUsingExternalForces"] = component.isUsingExternalForces;
		jsonFile["Mass"] = component.mass;
		jsonFile["Velocity"] = { component.velocity.x, component.velocity.y };
	}

	// Deserialises the data in PhysicsComponent
	void ComponentSerialiser::Deserialise(PhysicsComponent& component, nlohmann::ordered_json const& jsonFile) {
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		component.frictionFactor = GetData<float>(jsonFile, "FrictionFactor", component.frictionFactor);
		component.isUsingExternalForces = GetData<bool>(jsonFile, "IsUsingExternalForces", component.isUsingExternalForces);
		component.mass = GetData<float>(jsonFile, "Mass", component.mass);
		component.velocity.x = GetArrayData<float>(jsonFile, "Velocity", 0, component.velocity.x);
		component.velocity.y = GetArrayData<float>(jsonFile, "Velocity", 1, component.velocity.y);
	}

	// Serialises the data in TransformComponent
	void ComponentSerialiser::Serialise(TransformComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		// Places the data in the written container before writing data
		jsonFile["FollowParent"] = component.followParent;
		jsonFile["LocalPosition"] = { component.localPosition.x, component.localPosition.y };
		jsonFile["Parent"] = component.parent;
		jsonFile["Position"] = { component.position.x, component.position.y };
		jsonFile["Rotation"] = component.rotation;
		jsonFile["Scale"] = { component.scale.x, component.scale.y };
		jsonFile["Tag"] = component.tag;
	}

	// Deserialises the data in TransformComponent
	void ComponentSerialiser::Deserialise(TransformComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		component.followParent = GetData<bool>(jsonFile, "FollowParent", component.followParent);
		component.localPosition.x = GetArrayData<float>(jsonFile, "LocalPosition", 0, component.localPosition.x);
		component.localPosition.y = GetArrayData<float>(jsonFile, "LocalPosition", 1, component.localPosition.y);
		component.parent = GetData<size_t>(jsonFile, "Parent", component.parent);
		component.position.x = GetArrayData<float>(jsonFile, "Position", 0, component.position.x);
		component.position.y = GetArrayData<float>(jsonFile, "Position", 1, component.position.y);
		component.rotation = GetData<float>(jsonFile, "Rotation", component.rotation);
		component.scale.x = GetArrayData<float>(jsonFile, "Scale", 0, component.scale.x);
		component.scale.y = GetArrayData<float>(jsonFile, "Scale", 1, component.scale.y);
		component.tag = GetData<size_t>(jsonFile, "Tag", component.tag);
	}

	// Serialises the data in TextureComponent
	void ComponentSerialiser::Serialise(TextureComponent const& component, nlohmann::ordered_json& jsonFile) {
		// Places the data in the written container before writing data
		jsonFile["ModelReference"] = component.GetModelRef();
		jsonFile["ShaderReference"] = component.GetShaderRef();
		jsonFile["Layer"] = component.layer;
	}

	// Deserialises the data in TextureComponent
	void ComponentSerialiser::Deserialise(TextureComponent& component, nlohmann::ordered_json const& jsonFile) {
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		component.modelRef_ = GetData<std::string>(jsonFile, "ModelReference", component.GetModelRef());
		component.shaderRef_ = GetData<std::string>(jsonFile, "ShaderReference", component.GetShaderRef());
		component.layer = GetData<int>(jsonFile, "Layer", component.layer);
	}

	// Serialises the data in CollisionComponent
	void ComponentSerialiser::Serialise(CollisionComponent const& component, nlohmann::ordered_json& jsonFile) {

		jsonFile["CollisionType"] = component.GetCollisionType();

		// Still not sure what to put for collision if any
	}

	// Deserialises the data in CollisionComponent
	void ComponentSerialiser::Deserialise(CollisionComponent& component, nlohmann::ordered_json const& jsonFile) {

		component.SetCollisionType(GetData<CollisionType>(jsonFile, "CollisionType", component.GetCollisionType()));

		// Still not sure what to put for collision if any
	}

	// Serialises the data in ColorComponent
	void ComponentSerialiser::Serialise(ColorComponent const& component, nlohmann::ordered_json& jsonFile) {
		// Places the data in the written container before writing data
		jsonFile["ModelReference"] = component.GetModelRef();
		jsonFile["ShaderReference"] = component.GetShaderRef();
		jsonFile["RGBAColor"] = { component.color_.red ,component.color_.green,
								component.color_.blue ,component.color_.alpha };
		jsonFile["Layer"] = component.layer;
	}

	// Deserialises the data in ColorComponent
	void ComponentSerialiser::Deserialise(ColorComponent& component, nlohmann::ordered_json const& jsonFile) {
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		component.modelRef_ = GetData<std::string>(jsonFile, "ModelReference", component.GetModelRef());
		component.shaderRef_ = GetData<std::string>(jsonFile, "ShaderReference", component.GetShaderRef());
		component.color_.red = GetArrayData<float>(jsonFile, "RGBAColor", 0, component.color_.red);
		component.color_.green = GetArrayData<float>(jsonFile, "RGBAColor", 1, component.color_.green);
		component.color_.blue = GetArrayData<float>(jsonFile, "RGBAColor", 2, component.color_.blue);
		component.color_.alpha = GetArrayData<float>(jsonFile, "RGBAColor", 3, component.color_.alpha);
		component.layer = GetData<int>(jsonFile, "Layer", component.layer);
	}

	// Serialises the data in LogicComponent
	void ComponentSerialiser::Serialise(LogicComponent const& component, nlohmann::ordered_json& jsonFile) 
	{
		jsonFile["Behaviour"] = component.behaviour;
	}

	// Deserialises the data in LogicComponent
	void ComponentSerialiser::Deserialise(LogicComponent& component, nlohmann::ordered_json const& jsonFile) 
	{
		component.behaviour = GetData<std::string>(jsonFile, "Behaviour", component.behaviour);
	}

	// Serialises the data in CameraComponent
	void ComponentSerialiser::Serialise(CameraComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		jsonFile["CameraHeight"] = component.cameraHeight;
		jsonFile["Rotation"] = component.rotationInDegree;
	}

	// Deserialises the data in CameraComponent
	void ComponentSerialiser::Deserialise(CameraComponent& component, nlohmann::ordered_json const& jsonFile, size_t index)
	{
		
		component.cameraIndex = index;
		component.cameraHeight = GetData<int>(jsonFile, "CameraHeight", component.cameraHeight);
		component.rotationInDegree = GetData<float>(jsonFile, "Rotation", 0);
	}

}