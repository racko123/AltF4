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

#include "../../Audio/audio_manager.hpp"
//#include "../../Components/component.hpp"
#include "../Transform/transform_component.hpp"	//for 3d sound later
#include <algorithm>	//for std::swap
//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
	class AudioComponent : public Component
	{
		public:
			
			friend class AudioSystem;

			//default constructor for audio component
			AudioComponent();

			//copy constructor
			//AudioComponent(AudioComponent& other);

			//copy assignment
			//AudioComponent& operator=(AudioComponent& other);

			//move constructor
			//AudioComponent(AudioComponent&& other) noexcept;

			//move assignment
			//AudioComponent& operator=(AudioComponent&& other) noexcept;

			//move swap
			//void swap(AudioComponent& other);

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