/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_system.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the audio component class.
\log        16/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "audio_system.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{

	AudioComponent::AudioComponent(size_t assetid, AudioLayer layer, float volume, bool loop)
		: assetId_(assetid), isLooping_(loop)
	{
		volumeData_.layerVolumes[layer] = volume;
	}

	int AudioComponent::GetAudioIdentifier() { return assetId_; }

	AudioLayer AudioComponent::GetAudioLayer() { return layer_; }

	bool AudioComponent::IsLooping() { return isLooping_; }

	//initializes the audio system by registering the AudioComponent,
	//this allows the system to interact with audio components
	void AudioSystem::Initialise()
	{
		//register audio components, every component must first be registered
		//allows the audio system to interact with the audio component
		COMPONENT_MANAGER.RegisterComponent<AudioComponent>("AudioComponent");
	}

	//updates the audio system
	void AudioSystem::Update()
	{
		//retrieve object pool for audio
		ObjectPool<AudioComponent>& audioPool = COMPONENT_MANAGER.GetComponentPool<AudioComponent>();

		//iterate through all active objects in the audio pool
		for (size_t index : audioPool.GetAllActiveObjectIndexes())
		{
			AudioComponent& audioComponent = audioPool.GetObjectReference(index);					//retrieve reference to audioComponent
			audioManager_.PlayAudio(audioComponent.GetAudioIdentifier(), audioComponent.GetAudioLayer(), audioComponent.IsLooping());	//play corresponding audio
		}
	}


	//cleans up or finalizes any resources when the audio system is no longer needed
	void AudioSystem::Terminate() {}

	//updates the individual audio components
	void AudioSystem::UpdateAudioComponent()
	{
	}

	void AudioSystem::AddAudioComponent(AudioComponent& component)
	{
		audioComponents_.push_back(component);
	}

	void AudioSystem::Play(AudioComponent& component, AudioManager& audioManager, float volume)
	{
		//retrieve the volume for the layer
		float volume = component.GetVolume(component.GetAudioLayer());
		audioManager.PlayAudio(component.GetAudioIdentifier(), AudioLayer::BGM, volume);

		if (component.IsLooping()) {
			//loooop
		}
	}
}