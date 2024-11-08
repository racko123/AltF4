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
	void AudioComponent::SetChannel(FMODChannelPtr channel) 
	{ 
		channel_ = channel; 
	}

	void AudioComponent::SetUpAudio(std::string const& fileName, float startVolume, bool loopable, bool playImmediate)
	{
		audioFile = fileName;
		volume = startVolume;
		isLooping = loopable;
		
		if (playImmediate)
		{ SetPlay(); }
	}

	void AudioComponent::SetResume() 
	{ 
		if (isPlaying && channel_ != nullptr) 
		{ 
			channel_->setPaused(false); 
			isPaused = false;
		}; 
	}

	void AudioComponent::SetVolume(float newVolume)
	{
		volume = newVolume;
		if (isPlaying && channel_ != nullptr)
		{ channel_->setVolume(newVolume); }
	}

	void AudioComponent::TogglePause()
	{
		if (isPaused) SetResume();
		else SetPause();
	}

	void AudioComponent::SetPause()
	{ 
		if (isPlaying && channel_ != nullptr) 
		{ 
			channel_->setPaused(true); 
			isPaused = true;
		}
	}

	void AudioComponent::SetPlay()
	{
		isPlaying = true;
		if (channel_ != nullptr)
		{
			// if channel is alr configured, set to start point and resume
			channel_->setPosition(0, FMOD_TIMEUNIT_MS);
			channel_->setPaused(false);
		}
		// else it is assumed channel is not set up properly, audio system will set up channel
	}

	void AudioComponent::SetStop() 
	{
		if (isPlaying && channel_ != nullptr)
		{
			channel_->stop();
			channel_ = nullptr;
			isPlaying = false;
		}
	}
}