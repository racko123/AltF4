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
	void AudioComponent::SetChannel(FMODChannelPtr channel) { channel_ = channel; }

	void AudioComponent::SetResume() { if (isPlaying && channel_ != nullptr) channel_->setPaused(false); }

	void AudioComponent::SetPause() { if (isPlaying && channel_ != nullptr) channel_->setPaused(true); }

	void AudioComponent::SetStop() { if (isPlaying && channel_ != nullptr) channel_->stop(); }
}