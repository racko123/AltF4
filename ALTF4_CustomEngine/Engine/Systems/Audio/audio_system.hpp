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

#include "../system.hpp"

#include "audio_component.hpp"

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

			void PauseAllAudio();
			void ResumeAllAudio();
			void ClearAllAudio();

			//this function plays an audio
			//void PlayAudio(
			//	std::string const& fileName,
			//	bool loop = true,
			//	float volumedB = 1.0f);

		private:
			bool pauseFlag = false;
			std::vector<size_t> pausedAudioCache{};
	}; //end of class AudioSystem

} //end of namespace Engine

#endif	// __AUDIO_SYSTEM__

			//old stuff and drafts

			//void PlayAudioOneShot(std::string const& fileName, float volumedB = 1.0f);

			//void PlayAudio(AudioComponent& audioComponent);

			//plays a sound
			//*void CreateAndPlayAudioComponent(AudioComponent& audioComponent,
			//AudioManager& audioManager,
			//FMOD::Sound const& sound,
			//float volume);
			
			//this function pauses all currently playing audio
			//void PauseAllAudio();

			//this function resumes audio that was previously paused by PauseAllAudio()
			//void ResumeAllAudio();

			//std::vector<size_t> audioList;	//list to store audio, meant for PauseAllAudio and ResumeAllAudio
			//std::string cache_name;			//to be used when checking if audio track is there


			//for 3D sound positioning later on
			//void Set3DListenerAndOrientation(const Vector3D& positionOfAudio = Vector3D{ 0, 0, 0 }, float volume = 0.0f);

			//useful because fmod uses linear scale,
			//db represents volume in a logarithmic scale, means is closer to human perception of loudness
			//float dbToVolume(float db);		//this function converts decibel values to linear volume values
			//float VolumeTodb(float volume);	//this function converts linear volume values to decibel values
			//FMOD_VECTOR VectorToFmod(const Vector3D& position);


			//void Play(AudioComponent& audioComponent, AudioManager& audioManager, float volume = 1.0f);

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
			void SetChannelvolume(int ChannelId, float volume);
			void StopChannel(int ChannelId);
			void StopAllChannels();
			bool IsPlaying(int ChannelId) const;*/
