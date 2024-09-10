/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       console.cpp
\author     Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief      This file contains the definitions for the Console class, which provides a
            logging system for the application. It supports different log levels
            and types, enabling easy categorization and control of log messages.
\log        07/09/24 - Created file
*/
//========================================================================================//

//===================//
//	HEADERS
//===================//

// Main header
#include "console.hpp"

//===================//
//	DEFINTIONS
//===================//

Engine::Console::Console()
    : consoleOutput(nullptr), currentLevel(LogLevel::All)
{

}

bool Engine::Console::init()
{
    // Allocate a console for the application
    AllocConsole();

    // Redirect standard input to the console       
    if (freopen_s(&consoleOutput, "CONIN$", "r", stdin))
    {
        MessageBox(nullptr, L"Failed to redirect standard input to the console!", L"Error", MB_ICONERROR);
        return false;
    }

    // Redirect standard output to the console       
    if (freopen_s(&consoleOutput, "CONOUT$", "w", stdout))
    {
        MessageBox(nullptr, L"Failed to redirect standard output to the console!", L"Error", MB_ICONERROR);
        return false;
    }

    std::cout << "Console successfully initialised" << std::endl;
    return true;
}

void Engine::Console::log(std::string const& message, LogType type)
{
    switch (type)
    {
        case LogType::Message:
            if (currentLevel != LogLevel::All) return;
            std::cout << message << std::endl;
            break;

        case LogType::Warning:
            if (currentLevel == LogLevel::IgnoreAll) return;
            std::cout << "Warning: " << message << std::endl;
            break;

        case LogType::Critical:
            std::cout << "Critical: " << message << std::endl;
            break;
    }
}

void Engine::Console::setLogLevel(LogLevel level)
{
    currentLevel = level;
}

void Engine::Console::generateCrashReport(std::string const& errorMessage)
{
    std::ofstream crashReportFile("crash_report.txt", std::ios::app);

    if (crashReportFile.is_open() == false)
    {
        log("A crash occured: Failed to generate crash report.", LogType::Critical);
        return;
    }

    std::time_t currentTime = std::time(nullptr);
    std::tm localTime;
    localtime_s(&localTime, &currentTime);
    static char const timeFormat[] = "%d/%m/%Y %H:%M:%S";

    crashReportFile << "====================================" << std::endl;
    crashReportFile << "Crash Report: " << std::put_time(&localTime, timeFormat) << std::endl;
    crashReportFile << "Error Message: " << errorMessage << std::endl;
    crashReportFile << "====================================" << std::endl;

    crashReportFile.close();

    log("A crash occurred: Report generated in crash_report.txt", LogType::Critical);
}

void Engine::Console::handleError(std::exception const& exception)
{
    generateCrashReport(exception.what());
}

void Engine::Console::terminate()
{
    FreeConsole();
}