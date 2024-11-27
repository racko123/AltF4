/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       audio_loader.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains the implementation of the AudioLoader struct.
            It is responsible for loading audio files.
\log        22/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "audio_loader.hpp"

// Reference to the audio manager
#include "audio_manager.hpp"

//===================//
//  DEFINITION
//===================//

//This function loads an audio file and prepares it for playback using the FMOD sound system
Engine::FMODSoundPtr Engine::AudioLoader::LoadAudioFile(
    AudioManager& manager,      // reference to audio manager which facilitates interactions with FMOD
    std::string const& filePath,// path to the audio file
    AudioType type)             // audio type (BGM/SFX)
{
    FMOD::Sound* audioFile;

    //determine the mode of the audio to be played based on the audio type
    FMOD_MODE mode;
    if (type == AudioType::BGM)     //if the audio type is a BGM,
    { mode = FMOD_LOOP_NORMAL; }    //set the mode to loop
    else                            //otherwise, 
    { mode = FMOD_DEFAULT; }        //set the mode to default, which is FMOD_LOOP_OFF

    //loads a sound from a file and prepares it for playback
        //first param contains a path to the audio file
        //second param is the FMOD mode
        //third param is advanced sound settings
        //fourth param is where the newly created sound object will be stored in
    FMOD_RESULT result = manager.GetSystem().createSound(filePath.c_str(), mode, nullptr, &audioFile);
    manager.CheckFMODResult(result);

    return audioFile; // FMODSoundPtr(audioFile, FMODSoundDeleter());
}