/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_system.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the audio component class.
\log        16/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __AUDIO_SYSTEM__
#define __AUDIO_SYSTEM__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

#include <vector>
#include "../system.hpp"
#include "audio_component.hpp"
#include "../../Audio/audio_loader.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class AudioSystem : public System
	{
		public:
			using System::System;

			//pure virtual functions must be overidden in derived classes

			//initialises the audio system by registering the AudioComponent
			//this allows the system to interact with audio components
			void Initialise() override;

			//updates the audio system
			void Update() override;

			//cleans up or finalizes any resources when the audio system is no longer needed
			void Terminate() override;

			void UpdateAudioComponent(AudioComponent& audioComponent);

			//this function plays an audio
			/*void PlayAudio(
				std::string const& fileName,
				bool loop,
				float volumedB = 1.0f);*/

			//void PlayAudioOneShot(std::string const& fileName, float volumedB = 1.0f);

			//void PlayAudio(AudioComponent& audioComponent);

			//this function pauses audio
			//void PauseAllAudio();

			//this function resumes audio
			//void ResumeAllAudio();

		private:
			std::vector<size_t> audioList;
			std::string cache_name;

	}; //end of class AudioSystem


} //end of namespace Engine

#endif	// __AUDIO_SYSTEM__

			//for 3D sound positioning later on

			//useful because db represent volume in a logarithmic scale, means is closer to human perception of loudness
			//fmod uses linear scale
			//void Set3DListenerAndOrientation(const Vector3D& positionOfAudio = Vector3D{ 0, 0, 0 }, float volume = 0.0f);
			//float dbToVolume(float db); //this function converts decibel values to linear volume values
			//float VolumeTodb(float volume); //this function converts linear volume values to decibel values
			//FMOD_VECTOR VectorToFmod(const Vector3D& vPosition);


			//void Play(AudioComponent& audioComponent, AudioManager& audioManager, float volume = 1.0f);

			//loads a sound

			//plays a sound
			//*void CreateAndPlayAudioComponent(AudioComponent& audioComponent,
			//AudioManager& audioManager,
			//FMOD::Sound const& sound,
			//float volume);

			//void PlaySound(AudioComponent& audioComponent, AudioManager& audioManager, FMOD::Sound const& sound, float volume);

			/*void LoadSound(const std::string& SoundName, bool is3D = true, bool isLooping = false, bool bStream = false);
			void UnLoadSound(const std::string& SoundName);*/

			/*SetChannel3DPosition(int ChannelID, const Vector3D& vPosition)
			void SetChannelVolume(FMODChannelPtr channel, float volume);
			void StopChannel(int ChannelId);
			void StopAllChannels();
			bool IsPlaying(int ChannelId) const;*/

			/*void LoadSound(const std::string& SoundName, bool is3D = true, bool isLooping = false, bool bStream = false);
			void UnLoadSound(const std::string& SoundName);
			void Set3dListenerAndOrientation(const Vector3D& positionOfAudio = Vector3D{ 0, 0, 0 }, float volume = 0.0f);
			void SetChannelvolume(int ChannelId, float volume);
			void StopChannel(int ChannelId);
			void StopAllChannels();
			bool IsPlaying(int ChannelId) const;*/

			//float dBToVolume(float dB) { return powf(10.f, 0.05f * dB); }
			//float VolumeTodB(float volume) { return 20.0f * log10f(volume); }

