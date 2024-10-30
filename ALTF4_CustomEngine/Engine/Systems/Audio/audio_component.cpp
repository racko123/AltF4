/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_component.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the audio component class.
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
	AudioComponent::AudioComponent()
		: volume(1.f), isPlaying(false), isMuted(false), isLooping(false), audioFile("") {}

	/*AudioComponent::AudioComponent() 
	: volume(1.f), isPlaying(false), isMuted(false), isLooping(false), audioFile("Megalovania"), channel_(nullptr) {}*/

	////copy constructor
	AudioComponent::AudioComponent(AudioComponent& other)
		: volume(other.volume),
		isPlaying(other.isPlaying),
		isMuted(other.isMuted),
		isLooping(other.isLooping),
		audioFile(other.audioFile)//,
		//channel_(std::move(other.channel_))
		//channel_{ std::make_unique<FMODChannelPtr>(*other.channel_) }
	{}

	//copy assignment
	AudioComponent& AudioComponent::operator=(AudioComponent& other)
	{
		if (this != &other)
		{
			volume = other.volume;
			isPlaying = other.isPlaying;
			isMuted = other.isMuted;
			isLooping = other.isLooping;
			audioFile = other.audioFile;

			//not sure how to manage unique ptr
			//releases any resource currently owned by otherptr and then takes ownership of the resource from it
			//so now channel_ owns the stuff from other.channel_, and other.channel_ is a nullptr
			//channel_.reset(other.channel_.release());
			//channel_.reset();
			//channel_ = std::move(other.channel_);
			//channel_.reset(other.channel_.get());
			//channel_ = std::make_unique<FMOD::Channel>(*other.channel_);
		}
		return *this;
	}

	//FMODChannelPtr& AudioComponent::GetChannel() { return channel_; }

	void AudioComponent::SetChannel(FMODChannelPtr channel) { channel_ = std::move(channel); }

	void AudioComponent::SetPause(FMODChannelPtr channel) { channel->setPaused(true); }

	void AudioComponent::SetStop(FMODChannelPtr channel) { channel->stop(); }
}