/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       error_info.hpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains declarations for a simple error handling utility to manage
            and convey error information within the application.
\log        07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __ERROR_INFO__ 
#define __ERROR_INFO__

//===================//
//  HEADERS
//===================//

// Provides the class std::exception which will be used to define ErrorInfo
#include <iostream>

// Provides string stream classes (istringstream, ostringstream, stringstream) for 
// input/output operations on strings
#include <sstream>

//===================//
//  DEFINES
//===================//

/**********************************************************************************/
/*!
\brief
    Throws an error with custom details including the file, function, and line number.

\param[in] message (std::string const&)
    The error message to be thrown.
*/
/**********************************************************************************/
#define THROW_ERROR(message) throw ErrorInfo(message, __FILE__, __FUNCTION__, __LINE__)

//===================//
//  DECLARATIONS
//===================//

/**********************************************************************************/
/*!
\brief
    A class that extends std::exception to include additional error context.
*/
/**********************************************************************************/
class ErrorInfo : public std::exception
{
    public:
        /**********************************************************************************/
        /*!
        \brief 
            Constructs an ErrorInfo object with detailed error information.

        \param[in] message (char const*)
            The error message describing the issue.

        \param[in] file (char const*)
            The name of the source file where the error occurred.

        \param[in] function (char const*)
            The function name where the error occurred.

        \param[in] line (int)
            The line number in the source file where the error occurred.
        */
        /**********************************************************************************/
        ErrorInfo(char const* message, char const* file, char const* function, int line);

        /**********************************************************************************/
        /*!
        \brief 
            Returns a detailed error message including file, function, and line information.

        \return char const*
            A C-style string containing the formatted error message.
        */
        /**********************************************************************************/
        char const* what() const override;
        
    protected:
        // The formatted error message containing file, function, and line number details
        std::string errorMessage;
};

#endif __ERROR_INFO__