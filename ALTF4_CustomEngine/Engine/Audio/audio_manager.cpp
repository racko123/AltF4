/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_manager.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for the audio component class.
\log        16/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header  
#include "audio_manager.hpp"

// Provides the FMOD Error Checks
// Included here since it can only be included where FMOD_ErrorString is used
#include <fmod_errors.h>

//===================//
//  DEFINITION
//===================//

namespace Engine
{
    void AudioManager::LoadAudioFile(std::string const& fileName, AudioType type)
    {
        // Load sound
        FMOD::Sound* audioFile;
        
        //determine the mode of the audio to be played based on the audio type
        FMOD_MODE mode;
        if (type == AudioType::BGM)     //if the audio type is a BGM,
        {
            mode = FMOD_LOOP_NORMAL;    //set the mode to loop
        }
        else                            //otherwise,
        {
            mode = FMOD_DEFAULT;        //set the mode to default, which is FMOD_LOOP_OFF
        }

        //loads a sound from a file and prepares it for playback
            //first param contains a path to the audio file
            //second param is the FMOD mode
            //third param is advanced sound settings
            //fourth param is where the newly created sound object will be stored in
        FMOD_RESULT result = system->createSound(fileName.c_str(), mode, nullptr, &audioFile);
        CheckFMODResult(result);

        audioMap[fileName] = audioFile; //store the audioFile into the soundMap
    }


    void AudioManager::PlayAudioFile(std::string const& fileName, float volume)
    {
        auto audioFinder = audioMap.find(fileName);
        if (audioFinder == audioMap.end())                                      //if cannot find the audio,
        {
            throw("Audio file cannot be found in the audio map: " + fileName);  //throw error message
        }
        FMOD::Channel* channel = nullptr;

        //plays a sound
        //(Sound *sound, ChannelGroup *channelgroup, bool paused, Channel **channel);
        FMOD_RESULT result = system->playSound(audioFinder->second, nullptr, false, &channel);
        //set volume later
        CheckFMODResult(result);    //check if the audio was played successfully
        if (channel != nullptr)         //if something is playing,
        {
            if (volume >= 0.f && volume <= 1.f)
            {
                channel->setVolume(volume); //set the volume of that channel
            }
            else
            {
                channel->setVolume(1.f);
            }
        }
    }   


    void AudioManager::CheckFMODResult(FMOD_RESULT result)
    {
        if (result != FMOD_OK)  //FMOD_OK means no errors. if there are errors,
        {
            std::ostringstream oss;
            oss << "FMOD Error: " << FMOD_ErrorString(result);  //print error string to the output stream
            THROW_ERROR(oss.str());                             //and throw error
        }
    }


    void AudioManager::Initialise(int maxChannels)
	{
        //create the FMOD system
        FMOD_RESULT result = FMOD::System_Create(&system);
        CheckFMODResult(result);    //check if the system was created successfully

        //initialize FMOD system
        result = system->init(maxChannels, FMOD_INIT_NORMAL, nullptr);
        CheckFMODResult(result);    //check if the system was initialised successfully
	}


    void AudioManager::Terminate()
    {
        if (system != nullptr)  //check if the system pointer is valid before cleaning up
        {
            system->close();    //close the FMOD system
            system->release();  //release resources for FMOD system
        }
    }

} // end of namespace Engine