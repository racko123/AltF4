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

	//FMODChannelPtr& AudioComponent::GetChannel() { return channel_; }

	void AudioComponent::SetChannel(FMODChannelPtr channel) { channel_ = std::move(channel); }

	void AudioComponent::SetPause(FMODChannelPtr channel) { channel->setPaused(true); }

	void AudioComponent::SetStop(FMODChannelPtr channel) { channel->stop(); }
}