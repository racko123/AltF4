/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       error_info.cpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains definitions for a simple error handling utility to manage 
            and convey error information within the application.
\log        07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "error_info.hpp"

//===================//
//  DEFINTIONS
//===================//

ErrorInfo::ErrorInfo(char const* message, char const* file, char const* function, int line)
{
    std::ostringstream exceptionString;
    exceptionString << message << std::endl;
    exceptionString << "Source File: " << file << std::endl;
    exceptionString << "Function: " << function << std::endl;
    exceptionString << "Line: " << line;
    errorMessage = exceptionString.str();
}

char const* ErrorInfo::what() const
{
    return errorMessage.c_str();
}