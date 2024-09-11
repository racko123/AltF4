/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		console.cpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the definitions for the Console class, which provides a
            console for debug logging through std::cout and std::cerr.
\log		07/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "console.hpp"

//===================//
//  DEFINITIONS
//===================//

bool Window::Console::initialise()
{
    if (AllocConsole() == false)
    {
        return false;
    }

    freopen_s(&consoleFile_, "CONOUT$", "w", stdout);
    freopen_s(&consoleFile_, "CONOUT$", "w", stderr);
    freopen_s(&consoleFile_, "CONIN$", "r", stdin);
    
    return true;
}

void Window::Console::terminate()
{
    FreeConsole();
}

void Window::Console::handleException(std::exception const& exception)
{
    std::cerr << "An exception is thrown, generating error report!" << std::endl;
    generateErrorReport(exception.what());
}

void Window::Console::generateErrorReport(std::string const& errorMessage)
{
    std::ofstream errorReportFile("error_report.txt", std::ios::app);

    if (errorReportFile.is_open() == false)
    {
        std::cerr << "Failed to generate report!" << std::endl;
        return;
    }

    errorReportFile << "====================================" << std::endl;
    errorReportFile << "Error Message: " << errorMessage << std::endl;
    errorReportFile << "====================================" << std::endl;

    errorReportFile.close();

    std::cerr << "Report generated in error_report.txt!" << std::endl;
}