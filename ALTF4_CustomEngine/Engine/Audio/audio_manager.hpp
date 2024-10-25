/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for the audio manager.
			It handles playing of audio files and has an interface for adjusting
			audio-related settings.
\log        16/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AUDIO_MANAGER__
#define __AUDIO_MANAGER__

//===================//
//  HEADERS
//===================//

#include <string>
#include <unordered_map>
#include <iostream>

#include "audio_loader.hpp"

static Engine::AudioLoader audioLoader;


namespace Engine
{
	//this enum class defines the layers of audio
	enum class AudioLayer : char
	{
		Master,	//global audio layer, controls overall volume of all layers
		BGM,	//background music
		SFX		//sound effects
	};

	//this struct stores and manages volume settings for different audio layers in the system
	struct VolumeData
	{
		float masterVolume = 1.f;	//global setting

		//map to control specific audio layer volumes	
		std::unordered_map<AudioLayer, float> layerVolumes
		{
			{ AudioLayer::BGM, 1.0f },
			{ AudioLayer::SFX, 1.0f }
		};
	};

	class AudioManager
	{
		public:
			//private members accessible by audio loader class
			friend class AudioLoader;

			//constructor for AudioManager
			AudioManager();

			//initialises the FMOD system
			void Initialise();

			//unique ptr will release its own resources, dont need ShutDown()
			//void ShutDown();

			void CheckFMODResult(FMOD_RESULT result);

			//plays audio for the specific audio layer
			FMOD::Channel* PlayAudio(size_t assetid, AudioLayer layer, float volume = 1.0f, bool loop = false);

			//stops audio for the specific audio layer
			void StopAudio(FMOD::Channel* channel);

			//stops audio for all layers
			void StopAllAudio();

			//void FadeIn(FMOD::Channel* channel, float duration);
			//void FadeOut(FMOD::Channel* channel, float duration);

			//modifier for the master volume
			void SetMasterVolume(float volume);

			//modifier for the volume of the specific audio layer
			void SetLayerVolume(AudioLayer layer, float volume);	

			//modifier for the volume of the channel, where channel refers to different audio that can be categorized under each layer
			void SetChannelVolume(FMOD::Channel* channel, float volume);

			VolumeData GetVolumeData() const;					//accessor
			void SetVolumeData(const VolumeData& volumeData);	//modifier

		private:
			std::unique_ptr<FMOD::System> fmodSystem_;	//unique ptr will release its own resources, dont need ShutDown()
			VolumeData volumeData_;
			AudioLoader audioLoader_;

	};	//end of class AudioManager

} //end of namespace Engine

#endif	// __AUDIO_MANAGER__