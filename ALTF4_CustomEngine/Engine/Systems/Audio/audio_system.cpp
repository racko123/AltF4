/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_system.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the function definitions for the AudioSystem class, which 
            is responsible for managing audio playback across the engine.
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
		// This function converts a decibel (dB) value to its corresponding linear volume scale
		float dBToVolume(float dB)		{ return powf(10.f, 0.05f * dB); }

		// This function converts a linear volume value to its corresponding decibel (dB) scale.
		float VolumeTodB(float volume)	{ return 20.0f * log10f(volume); }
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

	// This function updates the audio system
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

		AUDIO_MANAGER.UpdateFMODSystem();
	}

	// This function cleans up or finalizes any resources when the audio system is no longer needed
	void AudioSystem::Terminate() {}

	// This function updates the audio component
	void AudioSystem::UpdateAudioComponent(AudioComponent& component)
	{
		if (component.isPlaying == false ||	//not playing audio
			(component.channel_ != nullptr &&	//channel is still valid
				component.audioFile == component.audioFileCache)) // audio file hasn't changed
			return;

		// Handle audio file change by stopping the current channel and updating the cache
		if (component.audioFile != component.audioFileCache)
		{
			// cache prev flag
			bool isPrevPlaying = component.isPlaying;
			// stop the current audio channel since we are loading a different one
			component.SetStop();
			// update cahces and set to prev flags
			component.audioFileCache = component.audioFile;
			component.isPlaying = isPrevPlaying;
		}

		AssetManager& assetManager = services_.GetAssetManager();
		AudioManager& audioManager = services_.GetAudioManager();

		// Check if the audio file exists and create the corresponding channel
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

	// This function pauses all audio currently playing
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

	// This function pauses all audio previously paused
	void AudioSystem::ResumeAllAudio()
	{
		// resume should only be done if PauseAllAudio is first called
		if (pauseFlag == false)
		{
			Window::Console::Log("ResumeAllAudio was called unnecessarily. Nothing was paused beforehand");
			return;
		}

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

	// This function clears all currently active audio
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

}	//end of namespace Engine