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
		//jsonFile["Layer"] = component.layer;
	}

	// Deserialises the data in TextureComponent
	void ComponentSerialiser::Deserialise(TextureComponent& component, nlohmann::ordered_json const& jsonFile) {
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		component.modelRef_ = GetData<std::string>(jsonFile, "ModelReference", component.GetModelRef());
		component.shaderRef_ = GetData<std::string>(jsonFile, "ShaderReference", component.GetShaderRef());
		//component.layer = GetData<int>(jsonFile, "Layer", component.layer);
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
	void ComponentSerialiser::Deserialise(CameraComponent& component, nlohmann::ordered_json const& jsonFile)
	{		
		component.cameraHeight = GetData<int>(jsonFile, "CameraHeight", component.cameraHeight);
		component.rotationInDegree = GetData<float>(jsonFile, "Rotation", 0);
		component.mainCamera = GetData<bool>(jsonFile, "MainCamera", false);
	}

	// Serialises the data in AudioComponent
	void ComponentSerialiser::Serialise(AudioComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		jsonFile["AudioFile"] = component.audioFile;
		jsonFile["Volume"] = component.volume;
		jsonFile["IsLooping"] = component.isLooping;
		jsonFile["IsPlaying"] = component.isPlaying;
	}

	// Deserialises the data in AudioComponent
	void ComponentSerialiser::Deserialise(AudioComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		component.audioFile = GetData<std::string>(jsonFile, "AudioFile", component.audioFile);
		component.volume = GetData<float>(jsonFile, "Volume", component.volume);
		component.isLooping = GetData<bool>(jsonFile, "IsLooping", component.isLooping);
		component.isPlaying = GetData<bool>(jsonFile, "IsPlaying", component.isPlaying);
	}

	// Serialises the data in AnimationComponent
	void ComponentSerialiser::Serialise(AnimationComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		// serialize all animations
		for (const auto& [animName, animData] : component.animations_)
		{
			auto& animJson = jsonFile["Animations"][animName];

			// animation metadata
			animJson["TextureName"] = animData.textureName;
			animJson["TextureFile"] = animData.textureFile;
			animJson["TextureID"] = animData.textureID;
			animJson["IsLooping"] = animData.isLooping;
			animJson["TotalDuration"] = animData.totalDuration;

			// frame data
			auto& framesJson = animJson["Frames"];
			for (const auto& frame : animData.frames)
			{
				nlohmann::json frameJson;
				frameJson["x"] = frame.x;
				frameJson["y"] = frame.y;
				frameJson["width"] = frame.width;
				frameJson["height"] = frame.height;
				frameJson["duration"] = frame.duration;
				framesJson.push_back(frameJson);
			}
		}

		// store current animation state
		if (!component.currentAnimation_.empty())
		{
			jsonFile["CurrentAnimation"] = component.currentAnimation_;
			jsonFile["CurrentFrame"] = component.currentFrame_;
			jsonFile["ElapsedTime"] = component.elapsedTime;
			jsonFile["IsActive"] = component.isActive;
			jsonFile["IsLooping"] = component.isLooping;
			jsonFile["PlaybackSpeed"] = component.playbackSpeed;
			jsonFile["Layer"] = component.layer;
		}
	}

	// Deserialises the data in AnimationComponent
	void ComponentSerialiser::Deserialise(AnimationComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// if no animations
		if (!jsonFile.contains("Animations")) { return; }

		const auto& animations = jsonFile["Animations"];
		for (const auto& [animName, animData] : animations.items())
		{
			// check for required animation data
			if (!animData.contains("Frames") ||
				!animData.contains("TextureName") ||
				!animData.contains("TextureFile"))
			{
				continue;
			}

			// create frames vector
			std::vector<SpriteSheet> frames;
			for (const auto& frameJson : animData["Frames"])
			{
				SpriteSheet frame;
				frame.x = GetData<int>(frameJson, "x", 0);
				frame.y = GetData<int>(frameJson, "y", 0);
				frame.width = GetData<int>(frameJson, "width", 0);
				frame.height = GetData<int>(frameJson, "height", 0);
				frame.duration = GetData<float>(frameJson, "duration", 0.1f);
				frames.push_back(frame);
			}

			// Get animation metadata with default values
			std::string textureName = GetData<std::string>(animData, "TextureName", "");
			GLuint textureID = GetData<GLuint>(animData, "TextureID", 0);
			bool isLooping = GetData<bool>(animData, "IsLooping", false);

			// Add animation if we have valid frames
			if (!frames.empty())
			{
				component.AddAnimation(animName, textureID, textureName, frames, isLooping);
			}
		}

		// restore animation state
		if (jsonFile.contains("CurrentAnimation"))
		{
			std::string currentAnim = jsonFile["CurrentAnimation"].get<std::string>();
			component.PlayAnimation(currentAnim);

			component.currentFrame_ = GetData<size_t>(jsonFile, "CurrentFrame", 0);
			component.elapsedTime = GetData<float>(jsonFile, "ElapsedTime", 0.0f);
			component.isActive = GetData<bool>(jsonFile, "IsActive", false);
			component.isLooping = GetData<bool>(jsonFile, "IsLooping", false);
			component.playbackSpeed = GetData<float>(jsonFile, "PlaybackSpeed", 1.0f);
			component.layer = GetData<int>(jsonFile, "Layer", 0);
		}
	}

	void ComponentSerialiser::Serialise(TimerComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		// nothing to serialise
		UNREFERENCED_PARAMETER(component);
		UNREFERENCED_PARAMETER(jsonFile);
	}

	void ComponentSerialiser::Deserialise(TimerComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// nothing to deserialise
		UNREFERENCED_PARAMETER(component);
		UNREFERENCED_PARAMETER(jsonFile);
	}

	void ComponentSerialiser::Serialise(ForcesComponent const& component, nlohmann::ordered_json& jsonFile)
	{		
		for (auto const& force : component.forcesVector)
		{
			nlohmann::json forceJson;
			forceJson["Direction"] = { force.direction.x, force.direction.y };
			forceJson["Magnitude"] = force.magnitude;
			forceJson["Lifetime"] = force.lifetime;
			jsonFile["ForcesVector"].push_back(forceJson);
		}
	}

	void ComponentSerialiser::Deserialise(ForcesComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		component.forcesVector.clear();

		if (jsonFile.contains("ForcesVector")) 
		{
			for (const auto& forceJson : jsonFile["ForcesVector"]) 
			{
				Engine::Force force;
				if (forceJson.contains("Direction") && 
					forceJson["Direction"].is_array() && 
					forceJson["Direction"].size() == 2) 
				{
					force.direction.x = forceJson["Direction"][0];
					force.direction.y = forceJson["Direction"][1];
				}

				force.magnitude = forceJson.value("Magnitude", 0.0f);
				force.lifetime = forceJson.value("Lifetime", 0.0f);
				component.forcesVector.push_back(force);
			}
		}
	}

	void ComponentSerialiser::Serialise(TextComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		// Places the data in the written container before writing data
		//jsonFile["ShaderReference"] = component.GetShaderRef();
		jsonFile["FontName"] = component.fontName;
		jsonFile["TextContent"] = component.textContent;
		jsonFile["RGBAColor"] = { component.textColor.red ,component.textColor.green,
								component.textColor.blue ,component.textColor.alpha };
	}

	void ComponentSerialiser::Deserialise(TextComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		//component.shaderRef_ = GetData<std::string>(jsonFile, "ShaderReference", component.GetShaderRef());
		component.fontName = GetData<std::string>(jsonFile, "FontName", component.fontName);
		component.textContent = GetData<std::string>(jsonFile, "ShaderReference", component.textContent);
		component.textColor.red = GetArrayData<float>(jsonFile, "RGBAColor", 0, component.textColor.red);
		component.textColor.green = GetArrayData<float>(jsonFile, "RGBAColor", 1, component.textColor.green);
		component.textColor.blue = GetArrayData<float>(jsonFile, "RGBAColor", 2, component.textColor.blue);
		component.textColor.alpha = GetArrayData<float>(jsonFile, "RGBAColor", 3, component.textColor.alpha);
	}

}
