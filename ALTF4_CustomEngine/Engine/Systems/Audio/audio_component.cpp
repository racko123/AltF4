/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_component.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the function definitions for the AudioComponent class,
            which is responsible for managing audio playback in individual components.
\log        16/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "audio_component.hpp"

//===================//
//  DEFINITION
//===================//

namespace Engine
{
	// This function sets the audio channel
	void AudioComponent::SetChannel(FMODChannelPtr channel) 
	{ channel_ = channel; }

	// This function sets up the audio parameters
	void AudioComponent::SetUpAudio(std::string const& fileName,// The path to the audio file to be used
										float startVolume,		// The starting volume level of the audio
										bool loopable,			// Whether the audio should loop when finished
										bool playImmediate)		// Whether to start playing the audio immediately after setup
	{
		// Set up audio parameters
		audioFile = fileName;
		volume = startVolume;
		isLooping = loopable;
		
		if (playImmediate)	// if playImmediate,
		{ SetPlay(); }		// play the audio immediately after setup
	}

	// This function resumes audio playback
	void AudioComponent::SetResume() 
	{ 
		if (isPlaying && channel_ != nullptr) 
		{ 
			channel_->setPaused(false); 
			isPaused = false;
		}; 
	}

	// This function sets the volume of the audio playback.
	void AudioComponent::SetVolume(float newVolume)
	{
		volume = newVolume;
		if (isPlaying && channel_ != nullptr)
		{ channel_->setVolume(newVolume); }
	}

	// This function toggles the pause state of the audio playback.
	void AudioComponent::TogglePause()
	{
		if (isPaused) SetResume();	//if it is paused, resume it
		else SetPause();			//otherwise, pause it
	}

	// This function pauses audio playback.
	void AudioComponent::SetPause()
	{ 
		// Check if the audio is playing and the channel is still valid
		if (isPlaying && channel_ != nullptr)
		{ 
			channel_->setPaused(true);	//pause channel
			isPaused = true;			//mark channel as paused
		}
	}

	// This function plays audio playback from the beginning.
	void AudioComponent::SetPlay()
	{
		isPlaying = true;
		if (channel_ != nullptr)
		{
			// Resets the position to the beginning and resumes playback
			channel_->setPosition(0, FMOD_TIMEUNIT_MS);
			channel_->setPaused(false);
			isPaused = false;
		}
		// else it is assumed channel is not set up properly, audio system will set up channel
	}

	// This function stops audio playback and resets the channel.
	void AudioComponent::SetStop() 
	{
		if (isPlaying && channel_ != nullptr)
		{
			channel_->stop();	//stops the audio channel
			channel_ = nullptr;	//reset audio channel to nullptr
			isPlaying = false;	//mark as no longer playing
		}
	}

	float AudioComponent::GetCurrentPosition()
	{
		unsigned int currentPosition = 0;
		FMOD_RESULT result = channel_->getPosition(&currentPosition, FMOD_TIMEUNIT_MS);
		if (result != FMOD_OK)
		{
			Window::Console::LogV("FMOD error:", result);
		}
		return static_cast<float>(currentPosition);
	}

	void AudioComponent::SetCurrentPosition(float newPosition)
	{
		if (newPosition < 0) newPosition = 0;
		FMOD_RESULT result = channel_->setPosition(static_cast<unsigned int>(newPosition), FMOD_TIMEUNIT_MS);
		if (result != FMOD_OK)
		{
			Window::Console::LogV("FMOD error:", result);
		}
	}
}