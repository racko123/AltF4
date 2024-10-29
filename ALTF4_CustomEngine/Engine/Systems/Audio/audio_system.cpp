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
	//initializes the audio system by registering the AudioComponent,
	//this allows the system to interact with audio components
	void AudioSystem::Initialise()
	{
		//register audio components, every component must first be registered
		//allows the audio system to interact with the audio component
		COMPONENT_MANAGER.RegisterComponent<AudioComponent>("AudioComponent");
		//when registering, a std::type_index for audiocomponent is created.
		//it is a unique identifier for the component type
		//the audio component is also added into a container
	}

	//updates the audio system
	void AudioSystem::Update()
	{
		//retrieve object pool for audio components
		ObjectPool<AudioComponent>& audioPool = COMPONENT_MANAGER.GetComponentPool<AudioComponent>();

		//iterate through all active objects in the audio pool
			for (size_t index : audioPool.GetAllActiveObjectIndexes())
			{
				AudioComponent& audioComponent = audioPool.GetObjectReference(index);	//retrieve reference to audioComponent
				UpdateAudioComponent(audioComponent);
			}
	}

	//cleans up or finalizes any resources when the audio system is no longer needed
	void AudioSystem::Terminate() {}

	//void AudioSystem::UpdateAudioComponent(AudioComponent& audioComponent)
	//{
	//	if (!(audioComponent.isPlaying))	//if shit's not playin
	//	{
	//			erase
	//	}
	//}

	void AudioSystem::UpdateAudioComponent(AudioComponent& component) {
		(void)component;
	}

	//void AudioSystem::PlayAudio(
	//	std::string const& fileName,
	//	bool loop,
	//	float volumedB)
	//{
	//	//reference the assetManager and audioManager from services
	//	AssetManager& assetManager = services_.GetAssetManager();
	//	AudioManager& audioManager = services_.GetAudioManager();
	//	
	//	AudioComponent audioComponent;			//create an audio component
	//	if (assetManager.HasSound(fileName))	//check whether the assetmanager has this sound file. if have,
	//	{
	//		audioComponent.channel_ = audioManager.CreateAudioChannel(assetManager.GetMusic(fileName));	//create the audio channel
	//		audioComponent.volume = volumedB;	//set volume according to provided input
	//		audioComponent.isLooping = loop;	//set loop according to provided input
	//		audioComponent.isPlaying = true;	//set isPlaying to true
	//	}
	//	else	//if cannot find sound
	//	{ throw(fileName + " not found."); }

	//}

} //end of namespace Engine

	//void AudioSystem::PlayAudio(AudioComponent& audioComponent);

	//int AddAudioComponent(AudioManager& audioManager, FMOD::Sound const& sound, float volume) {
	//	auto audioComponent = std::make_unique<AudioComponent>();
	//	audioComponent->PlaySound(audioManager, sound, volume);
	//	audioComponents_.push_back(std::move(audioComponent));
	//	return audioComponents_.size() - 1; // Return index of the new component
	//}

	//void AudioSystem::PlaySound(
	//	AudioComponent& audioComponent, 
	//	AudioManager& audioManager,
	//	FMOD::Sound const& sound, 
	//	float volume)
	//{
	//	FMODChannelPtr newChannel = audioManager.CreateAudioChannel(sound);
	//	if (audioComponent.GetChannel() != nullptr)
	//	{
	//		audioComponent.GetChannel()->setVolume(volume);
	//	}
	//	audioComponentsVector.push_back(std::move(newChannel));
	//}

	//void AudioSystem::PlaySound(
	//	AudioComponent& audioComponent,
	//	AudioManager& audioManager,
	//	FMOD::Sound soundName)
	//{
	//	FMODChannelPtr channel = audioManager.CreateAudioChannel(soundName);
	//	audioComponent.GetChannel
	//}

	//void AudioSystem::PlaySound(
	//	AudioComponent& audioComponent,
	//	AudioManager& audioManager,
	//	const std::string& filePath,
	//	AudioType type,
	//	float volume,
	//	std::optional<bool> isLooping)
	//{
	//	FMODSoundPtr audioFile = AudioLoader::LoadAudioFile(audioManager, filePath, type);
	//	audioManager.CreateAudioChannel(*audioFile);
	//	audioComponent.GetChannel()->setVolume = volume;
	//	//audioComponent.GetChannel()->setMode = FMOD_LOOP_

	//	audioComponent.
	//}

	//void Play(AudioComponent& audioComponent, AudioManager& audioManager, float volume = 1.0f)
	//{
	//	audioManager.CreateAudioChannel(FMOD::Sound const& sound)
	//}

	/*void AudioSystem::SetChannelVolume(AudioComponent& audioComponent, float volume)
	{
		audioComponent.GetChannel
	}*/
