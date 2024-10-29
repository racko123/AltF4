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

	////move assignment
	//AudioComponent& AudioComponent::operator=(AudioComponent&& other)
	//{
	//	if (this != &other)
	//	{ swap(other); }
	//	return *this;
	//}

	////move constructor
	//AudioComponent::AudioComponent(AudioComponent&& other)
	//	: volume(other.volume),
	//	isPlaying(other.isPlaying),
	//	isMuted(other.isMuted),
	//	isLooping(other.isLooping),
	//	audioFile(std::move(other.audioFile)),
	//	channel_(std::move(other.channel_))
	//{}

	////move swap
	//void AudioComponent::swap(AudioComponent& other)
	//{
	//	std::swap(volume, other.volume);
	//	std::swap(isPlaying, other.isPlaying);
	//	std::swap(isMuted, other.isMuted);
	//	std::swap(isLooping, other.isLooping);
	//	std::swap(audioFile, other.audioFile);
	//	std::swap(channel_, other.channel_);
	//}

	////copy constructor
	//AudioComponent::AudioComponent(AudioComponent& other)
	//	: volume(other.volume),
	//	isPlaying(other.isPlaying),
	//	isMuted(other.isMuted),
	//	isLooping(other.isLooping),
	//	audioFile(other.audioFile)
	//	//channel_(std::make_unique<FMODChannelPtr>(other.channel_))
	//{
	//	//channel_->setVolume(other.volume);
	//	//channel_->isPlaying(&other.isPlaying);
	//	//channel->
	//}

	//copy assignment
	//AudioComponent& AudioComponent::operator=(AudioComponent& other)
	//{
	//	if (this != &other)
	//	{
	//		volume = other.volume;
	//		isPlaying = other.isPlaying;
	//		isMuted = other.isMuted;
	//		isLooping = other.isLooping;
	//		audioFile = other.audioFile;
	//		//channel_ = other.channel_;
	//	}
	//	return *this;
	//}

	//FMODChannelPtr& AudioComponent::GetChannel() { return channel_; }

	void AudioComponent::SetChannel(FMODChannelPtr channel) { channel_ = std::move(channel); }

	void AudioComponent::SetPause(FMODChannelPtr channel) { channel->setPaused(true); }

	void AudioComponent::SetStop(FMODChannelPtr channel) { channel->stop(); }
}