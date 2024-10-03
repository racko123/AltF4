/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       error_info.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file contains declarations for an error that extends std::exception
            to store more information of the exception that is thrown.
\log        11/09/24 - Created file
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

ErrorInfo::ErrorInfo(std::string const& message, char const* file, char const* function, int line)
{
    std::ostringstream exceptionString;
    exceptionString << message << std::endl;
    exceptionString << "Source File: " << file << std::endl;
    exceptionString << "Function: " << function << std::endl;
    exceptionString << "Line: " << line;
    errorMessage_ = exceptionString.str();
}

char const* ErrorInfo::what() const
{
    return errorMessage_.c_str();
}