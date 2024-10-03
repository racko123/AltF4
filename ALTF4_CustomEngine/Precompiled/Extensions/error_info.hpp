/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       error_info.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file contains declarations for an error that extends std::exception
            to store more information of the exception that is thrown.
\log        11/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __ERROR_INFO__ 
#define __ERROR_INFO__

//===================//
//  HEADERS
//===================//

// Provides the class std::exception which will be used to define ErrorInfo.
#include <iostream>

// Provides string stream classes (istringstream, ostringstream, stringstream) for 
// input/output operations on strings.
#include <sstream>

//===================//
//  DEFINES
//===================//

// Throws an error with details including the file, function, and line number.
#define THROW_ERROR(message) throw ErrorInfo(message, __FILE__, __FUNCTION__, __LINE__)

//===================//
//  DECLARATIONS
//===================//

// A class that extends std::exception to include additional error context.
class ErrorInfo : public std::exception
{
    public:
        // Parameterised constructor for the ErrorInfo class that includes the file, 
        // function, and line information.
        ErrorInfo(std::string const& message, char const* file, char const* function, int line);

        // Returns an error message including file, function, and line information.
        char const* what() const override;
        
    private:
        // The error message that includes file, function, and line number details.
        std::string errorMessage_;
};

#endif// __ERROR_INFO__