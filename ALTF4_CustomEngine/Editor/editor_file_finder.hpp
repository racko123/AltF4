/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		editor_file_finder.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains declarations of the helper class EditorFileFinder to find
            a file from a directory through a GUI pop up interface.
\log		11/10/24 - Create file
*/
//========================================================================================//

// Header Guard
#ifndef __EDITOR_FILE_FINDER__ 
#define __EDITOR_FILE_FINDER__

//===================//
//	HEADER
//===================//

// Include precompiled header for core engine
#include "../Engine/core_engine.hpp"

//===================//
//	DECLARATIONS
//===================//

namespace Editor
{
    class EditorFileFinder
    {
        public:
            // Parameterised constructor for file finder
            EditorFileFinder() : showFileFinder_(false), headerName_(), path_(), extension_(), callback_() {}

            // Use the file finder
            void UseFileFinder(std::string const& headerName, std::string const& path,
                std::string const& extension, std::function<void(const std::string&)> const& callback);

            // Draws the interface for the file finder
            void DrawFileFinder();

        private:
            // Flag to draw the file finder window
            bool showFileFinder_;

            // Params for the file finder window
            std::string headerName_;
            std::string path_;
            std::string extension_;

            // Callback when file finder finds a valid file and returns it
            std::function<void(std::string const&)> callback_;
    };
}

#endif // end of __EDITOR_FILE_FINDER__