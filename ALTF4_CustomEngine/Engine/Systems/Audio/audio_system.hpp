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
#include "../../../Precompiled/pch.hpp"

#include "../system.hpp"

namespace Engine
{

	class AudioComponent : public Component
	{
		public:
			//default constructor
			AudioComponent(size_t assetid, AudioLayer layer, float volume = 1.0f, bool loop = false);

			int GetAudioIdentifier();
			AudioLayer GetAudioLayer();
			bool IsLooping();
			float GetVolume(AudioLayer layer);

		private:
			size_t assetId_;          //ID for the audio asset
			//const std::string& audioFile_;
			AudioLayer layer_;
			bool isLooping_;
			FMOD::Channel* channel_;
			VolumeData volumeData_;	//an instance of volume data

	};	//end of class AudioComponent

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

			//update the audio component
			void UpdateAudioComponent();

			//void PlayAll();
			//void StopAll();

			void Play(AudioComponent& component, AudioManager& audioManager, float volume = 1.0f);

			//void Stop(AudioManager& audioManager) {}

			void AddAudioComponent(AudioComponent& component);


		private:
			std::vector<AudioComponent> audioComponents_;
			AudioManager audioManager_;
			//std::vector<std::unique_ptr<AudioComponent>> audioComponents_;

	}; //end of class AudioSystem

} //end of namespace Engine

#endif	// __AUDIO_SYSTEM__