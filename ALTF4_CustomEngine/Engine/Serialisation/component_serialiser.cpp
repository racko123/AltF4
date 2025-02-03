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

	// Serialises the data in 

	void ComponentSerialiser::Serialise(TextureComponent const& component, nlohmann::ordered_json& jsonFile) {
		// Places the data in the written container before writing data
		jsonFile["ModelReference"] = component.GetModelRef();
		jsonFile["ShaderReference"] = component.GetShaderRef();
		jsonFile["EnablePostProcessing"] = component.enablePostProcessing;
		jsonFile["EnableLighting"] = component.enableLighting;
		//jsonFile["Layer"] = component.layer;
	}

	// Deserialises the data in TextureComponent
	void ComponentSerialiser::Deserialise(TextureComponent& component, nlohmann::ordered_json const& jsonFile) {
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		component.modelRef_ = GetData<std::string>(jsonFile, "ModelReference", component.GetModelRef());
		component.shaderRef_ = GetData<std::string>(jsonFile, "ShaderReference", component.GetShaderRef());
		component.enablePostProcessing = GetData<bool>(jsonFile, "EnablePostProcessing", component.enablePostProcessing);
		component.enableLighting = GetData<bool>(jsonFile, "EnableLighting", component.enableLighting);
		//component.layer = GetData<int>(jsonFile, "Layer", component.layer);
	}

	// Serialises the data in ParticleCompoment
	void ComponentSerialiser::Serialise(ParticleComponent const& component, nlohmann::ordered_json& jsonFile) 
	{	
		jsonFile["emissionType"] = component.emissionType;
		jsonFile["speed"] = component.speed;
		jsonFile["threshold"] = component.threshold;
		jsonFile["particleCount"] = component.particleCount;
		jsonFile["directions"] = component.directions;
		jsonFile["particleSize"] = component.particleSize;
		jsonFile["RGBAColor"] = { component.particleColor.red ,component.particleColor.green,
								component.particleColor.blue ,component.particleColor.alpha };
		jsonFile["ModelReference"] = component.GetModelRef();
		jsonFile["ShaderReference"] = component.GetShaderRef();
	}

	// Deserialises the data in ParticleCompoment
	void ComponentSerialiser::Deserialise(ParticleComponent& component, nlohmann::ordered_json const& jsonFile) 
	{
		component.emissionType = GetData<int>(jsonFile, "emissionType", component.emissionType);
		component.particleCount = GetData<int>(jsonFile, "particleCount", component.particleCount);
		component.directions = GetData<int>(jsonFile, "directions", component.directions);
		component.particleSize = GetData<float>(jsonFile, "particleSize", component.particleSize);
		component.threshold = GetData<float>(jsonFile, "threshold", component.threshold);
		component.speed = GetData<float>(jsonFile, "speed", component.speed);
		component.particleColor.red = GetArrayData<float>(jsonFile, "RGBAColor", 0, component.particleColor.red);
		component.particleColor.green = GetArrayData<float>(jsonFile, "RGBAColor", 1, component.particleColor.green);
		component.particleColor.blue = GetArrayData<float>(jsonFile, "RGBAColor", 2, component.particleColor.blue);
		component.particleColor.alpha = GetArrayData<float>(jsonFile, "RGBAColor", 3, component.particleColor.alpha);
		component.modelRef_ = GetData<std::string>(jsonFile, "ModelReference", component.GetModelRef());
		component.shaderRef_ = GetData<std::string>(jsonFile, "ShaderReference", component.GetShaderRef());
	}

	// Serialises the data in LightComponent
	void ComponentSerialiser::Serialise(LightComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		jsonFile["range"] = component.range;
		jsonFile["brightness"] = component.brightness;
		jsonFile["RGBAColor"] = { component.color.red ,component.color.green,
								  component.color.blue ,component.color.alpha };
	}

	// Deserialises the data in LightComponent
	void ComponentSerialiser::Deserialise(LightComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		component.range = GetData<float>(jsonFile, "range", component.range);
		component.brightness = GetData<float>(jsonFile, "brightness", component.brightness);
		component.color.red = GetArrayData<float>(jsonFile, "RGBAColor", 0, component.color.red);
		component.color.green = GetArrayData<float>(jsonFile, "RGBAColor", 1, component.color.green);
		component.color.blue = GetArrayData<float>(jsonFile, "RGBAColor", 2, component.color.blue);
		component.color.alpha = GetArrayData<float>(jsonFile, "RGBAColor", 3, component.color.alpha);
	}

	// Serialises the data in CollisionComponent
	void ComponentSerialiser::Serialise(CollisionComponent const& component, nlohmann::ordered_json& jsonFile) 
	{
		jsonFile["CollisionType"] = component.GetCollisionType();
		jsonFile["Scale"] = { component.scale.x, component.scale.y};
		jsonFile["IsStatic"] = component.isStatic;
		jsonFile["EnableReflection"] = component.enableReflection;
	}

	// Deserialises the data in CollisionComponent
	void ComponentSerialiser::Deserialise(CollisionComponent& component, nlohmann::ordered_json const& jsonFile) 
	{
		component.SetCollisionType(GetData<CollisionType>(jsonFile, "CollisionType", component.GetCollisionType()));
		Vector2D scale{};
		scale.x = GetArrayData<float>(jsonFile, "Scale", 0, component.scale.x);
		scale.y = GetArrayData<float>(jsonFile, "Scale", 1, component.scale.y);
		component.scale = scale;
		component.isStatic = GetData<bool>(jsonFile, "IsStatic", false);
		component.enableReflection = GetData<bool>(jsonFile, "EnableReflection", false);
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

	void ComponentSerialiser::Serialise(AnimationComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		// serialize all animations
		for (const auto& [animName, animData] : component.animations_)
		{
			auto& animJson = jsonFile["Animations"][animName];

			// frame data
			std::vector<std::string> frames;
			for (const auto& frame : animData.frames)
			{
				frames.push_back(frame.textureName);
			}
			animJson["frames"] = frames;

			// animation properties
			animJson["frameDuration"] = animData.frames[0].duration;
			animJson["isLooping"] = animData.isLooping;
		}

		// store current animation state
		if (!component.currentAnimation.empty())
		{
			jsonFile["defaultAnimation"] = component.currentAnimation;
		}

		jsonFile["EnablePostProcessing"] = component.enablePostProcessing;
		jsonFile["EnableLighting"] = component.enableLighting;
	}

	void ComponentSerialiser::Deserialise(AnimationComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// if no animations
		if (!jsonFile.contains("Animations")) {	return; }

		const auto& animations = jsonFile["Animations"];

		for (const auto& [animName, animData] : animations.items())
		{
			// check for any wrong animation data
			if (!animData.contains("frames") ||
				!animData.contains("frameDuration") ||
				!animData.contains("isLooping"))
			{
				continue;
			}

			std::vector<std::string> frames;

			for (const auto& frame : animData["frames"])
			{
				if (frame.is_string())
				{
					frames.push_back(frame.get<std::string>());
				}
			}

			// GetData with default values
			float frameDuration = GetData<float>(animData, "frameDuration", 0.1f);
			bool isLooping = GetData<bool>(animData, "isLooping", false);

			if (!frames.empty())
			{
				component.AddAnimation(animName, frames, frameDuration, isLooping);
			}
		}

		// play default animation if it exists
		if (jsonFile.contains("defaultAnimation") && jsonFile["defaultAnimation"].is_string())
		{
			component.PlayAnimation(jsonFile["defaultAnimation"].get<std::string>());
		}

		component.enablePostProcessing = GetData<bool>(jsonFile, "EnablePostProcessing", component.enablePostProcessing);
		component.enableLighting = GetData<bool>(jsonFile, "EnableLighting", component.enableLighting);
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
		jsonFile["FontSize"] = component.fontSize;
		jsonFile["TextContent"] = component.textContent;
		jsonFile["TextAlignment"] = static_cast<char>(component.textAlignment);
		jsonFile["RGBAColor"] = { component.textColor.red ,component.textColor.green,
								component.textColor.blue ,component.textColor.alpha };
	}

	void ComponentSerialiser::Deserialise(TextComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// Searches for the written container before extracting the data to the referenced component
		// Uses GetData for safer derefencing, uses default values if key is missing
		//component.shaderRef_ = GetData<std::string>(jsonFile, "ShaderReference", component.GetShaderRef());
		component.fontName = GetData<std::string>(jsonFile, "FontName", component.fontName);
		component.fontSize = GetData<float>(jsonFile, "FontSize", component.fontSize);
		component.textAlignment = static_cast<TextAlignment>(GetData<char>(jsonFile, "TextAlignment", static_cast<char>(component.textAlignment)));
		component.textContent = GetData<std::string>(jsonFile, "TextContent", component.textContent);
		component.textColor.red = GetArrayData<float>(jsonFile, "RGBAColor", 0, component.textColor.red);
		component.textColor.green = GetArrayData<float>(jsonFile, "RGBAColor", 1, component.textColor.green);
		component.textColor.blue = GetArrayData<float>(jsonFile, "RGBAColor", 2, component.textColor.blue);
		component.textColor.alpha = GetArrayData<float>(jsonFile, "RGBAColor", 3, component.textColor.alpha);
	}

	void ComponentSerialiser::Serialise(DataComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		jsonFile["Data"] = component.value;
	}

	void ComponentSerialiser::Deserialise(DataComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		component.value = GetData<std::string>(jsonFile, "Data", component.value);
	}

	void ComponentSerialiser::Serialise(AIComponent const& component, nlohmann::ordered_json& jsonFile)
	{
		// nothing to serialise
		UNREFERENCED_PARAMETER(component);
		UNREFERENCED_PARAMETER(jsonFile);
	}

	void ComponentSerialiser::Deserialise(AIComponent& component, nlohmann::ordered_json const& jsonFile)
	{
		// nothing to deserialise
		UNREFERENCED_PARAMETER(component);
		UNREFERENCED_PARAMETER(jsonFile);
	}
}
