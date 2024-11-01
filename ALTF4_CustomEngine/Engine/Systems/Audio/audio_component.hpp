/*========================================================================================//
|  all content © 2024/2025 digipen institute of technology singapore. all rights reserved. |
//========================================================================================*/
/*!
\file       audio_component.hpp
\author     ang zi hui (a.zihui@digipen.edu)
\brief      
\log        16/10/24 - created file
*/
//========================================================================================//

// header guard
#ifndef __AUDIO_COMPONENT__
#define __AUDIO_COMPONENT__

//===================//
//  headers
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "../../Components/component.hpp"

//#include "../Transform/transform_component.hpp"	//for 3d sound later

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	// unique ptr wrapper for channels
	//struct FMODChannelDeleter
	//{
	//	inline void operator()(FMOD::Channel*) const
	//	{
	//		// do not delete directly
	//		// handled by fmod
	//	}
	//};
	using FMODChannelPtr = FMOD::Channel*;// , FMODChannelDeleter > ;
	// std::unique_ptr<Channel> 

	class AudioComponent : public Component
	{
		public:
			
			friend class AudioSystem;

			//default constructor for audio component
			AudioComponent();

			//variables
			float volume;
			bool isPlaying;
			bool isMuted;
			bool isLooping;
			std::string audioFile;

			void SetPause(FMODChannelPtr channel);
			void SetStop(FMODChannelPtr channel);

		private:
			//this function assigns a specific audio channel to the audio component
			void SetChannel(FMODChannelPtr channel);

			FMODChannelPtr channel_;
	};	//end of class AudioComponent

} //end of namespace Engine

#endif	// __AUDIO_COMPONENT__