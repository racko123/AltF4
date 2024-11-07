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
	// anonymous namespace // helper functions
	namespace
	{
		float dBToVolume(float dB) { return powf(10.f, 0.05f * dB); }
		float VolumeTodB(float volume) { return 20.0f * log10f(volume); }
	}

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

		// Pause All Audio
		EventCallbackIdentifier onGameStateChange = EVENT_MANAGER.RegisterCallback([this](EventContext const& context)
			{
				auto& data = context.GetContext<EventType::OnGameStateChange>();
				switch (static_cast<GameState>(data)) // char to GameState
				{
					case GameState::Paused:
						PauseAllAudio();
						break;

					case GameState::Resume:
						ResumeAllAudio();
						break;

					case GameState::Stopped:
						ClearAllAudio();
						break;
				}
			});
		EVENT_MANAGER.Subscribe<EventType::OnGameStateChange>(onGameStateChange);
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

	void AudioSystem::UpdateAudioComponent(AudioComponent& component)
	{
		if (component.isPlaying == false ||
			(component.channel_ != nullptr && component.audioFile == component.audioFileCache)) return;

		component.audioFileCache = component.audioFile;

		AssetManager& assetManager = services_.GetAssetManager();
		AudioManager& audioManager = services_.GetAudioManager();

		if (assetManager.HasSound(component.audioFile))
		{
			component.SetChannel(audioManager.CreateAudioChannel(assetManager.GetSound(component.audioFile)));
			component.channel_->setMode(component.isLooping ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF);
			component.channel_->setVolume(component.volume);
			//component.channel_->setPaused(true);
		}
		else if (assetManager.HasMusic(component.audioFile))
		{
			component.SetChannel(audioManager.CreateAudioChannel(assetManager.GetMusic(component.audioFile)));
			component.channel_->setMode(component.isLooping ? FMOD_LOOP_NORMAL : FMOD_LOOP_OFF);
			component.channel_->setVolume(component.volume);
			//component.channel_->setPaused(true);
		}
	}
	void AudioSystem::PauseAllAudio()
	{
		// clear cache
		pausedAudioCache.clear();

		//retrieve object pool for audio components
		ObjectPool<AudioComponent>& audioPool = COMPONENT_MANAGER.GetComponentPool<AudioComponent>();

		//iterate through all active objects in the audio pool
		for (size_t index : audioPool.GetAllActiveObjectIndexes())
		{
			AudioComponent& audioComponent = audioPool.GetObjectReference(index);
			if (audioComponent.isPlaying)
			{
				audioComponent.SetPause();
				pausedAudioCache.push_back(index);
			}
		}

		// set flag
		pauseFlag = true;
	}

	void AudioSystem::ResumeAllAudio()
	{
		// resume should only be done if PauseAllAudio is first called
		if (pauseFlag == false) THROW_ERROR("ResumeAllAudio was called unnecessarily. Nothing was paused beforehand");

		//retrieve object pool for audio components
		ObjectPool<AudioComponent>& audioPool = COMPONENT_MANAGER.GetComponentPool<AudioComponent>();

		for (size_t index : pausedAudioCache)
		{
			AudioComponent& audioComponent = audioPool.GetObjectReference(index);
			audioComponent.SetResume();
		}

		pausedAudioCache.clear();
		pauseFlag = false;
	}

	void AudioSystem::ClearAllAudio()
	{
		//retrieve object pool for audio components
		ObjectPool<AudioComponent>& audioPool = COMPONENT_MANAGER.GetComponentPool<AudioComponent>();

		//iterate through all active objects in the audio pool
		for (size_t index : audioPool.GetAllActiveObjectIndexes())
		{
			AudioComponent& audioComponent = audioPool.GetObjectReference(index);
			audioComponent.SetStop();
		}
	}

	//this function plays an audio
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
	//		audioManager.CreateAudioChannel(assetManager.GetMusic(fileName));	//create the audio channel
	//		audioComponent.volume = volumedB;	//set volume according to provided input
	//		audioComponent.isLooping = loop;	//set loop according to provided input
	//		audioComponent.isPlaying = true;	//set isPlaying to true
	//		
	//		//if (loop == true)
	//		//{ audioComponent.channel_->setMode(FMOD_LOOP_NORMAL); }
	//		//else
	//		//{ audioComponent.channel_->setMode(FMOD_LOOP_OFF); }
	//		//audioComponent.channel_->setVolume(dBToVolume(volumedB));
	//	}
	//	else	//if cannot find sound
	//	{ throw(fileName + " not found."); }
	//}

} //end of namespace Engine

	//void AudioSystem::PlayAudio(AudioComponent& audioComponent);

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

	
