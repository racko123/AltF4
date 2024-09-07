/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file		console.hpp
\author		Kok Rui Huang (ruihuang.kok@digipen.edu)
\brief		This file contains the declarations for the Console class, which provides a
			logging system for the application. It supports different log levels
			and types, enabling easy categorization and control of log messages.
\log		07/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __CONSOLE__ 
#define __CONSOLE__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../pch.hpp"

//===================//
//  DEFINES
//===================//

/**********************************************************************************/
/*!
\brief
	Logs a standard message using the console's logging system.

\param[in] message (std::string const&)
	The message to be logged as a standard log message.
*/
/**********************************************************************************/
#define LOG(message) Engine::Console::getInstance().log(message)

/**********************************************************************************/
/*!
\brief
	Logs a warning message using the console's logging system.

\param[in] message (std::string const&)
	The message to be logged as a standard log message.
*/
/**********************************************************************************/
#define LOG_WARNING(message) Engine::Console::getInstance().log(message, LogType::Warning)

/**********************************************************************************/
/*!
\brief
	 Logs a critical error message using the console's logging system.

\param[in] message (std::string const&)
	The message to be logged as a standard log message.
*/
/**********************************************************************************/
#define LOG_CRITICAL(message) Engine::Console::getInstance().log(message, LogType::Critical)

/**********************************************************************************/
/*!
\brief
	Handles an exception by logging the error and generating a crash report.

\param[in] exception (std::exception const&)
	The exception to be handled.
*/
/**********************************************************************************/
#define HANDLE_EXCEPTION(exception) Engine::Console::getInstance().handleError(exception)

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

namespace Engine
{
	/**********************************************************************************/
	/*!
	\brief
		A singleton class that manages logging, error handling, and crash reporting.
	*/
	/**********************************************************************************/
	class Console : public Singleton<Console>
	{
		public:
			/**********************************************************************************/
			/*!
			\brief
				The types of log messages that can be output by the console.
			*/
			/**********************************************************************************/
			enum class LogType : char
			{
				Message,
				Warning,
				Critical
			};

			/**********************************************************************************/
			/*!
			\brief
				The verbosity of logs output by the console.
			*/
			/**********************************************************************************/
			enum class LogLevel : char
			{
				All,
				WarningsOnly,
				IgnoreAll
			};

			/**********************************************************************************/
			/*!
			\brief
				Default constructor for the Console class.
			*/
			/**********************************************************************************/
			Console();

			/**********************************************************************************/
			/*!
			\brief
				Initializes the console output.

			\return bool
				Returns true if the console is successfully initialized.
			*/
			/**********************************************************************************/
			bool init();

			/**********************************************************************************/
			/*!
			\brief
				Logs a message with the specified log type.

			\param[in] message (std::string const&)
				The message to log.

			\param[in] type (LogType)
				The log type (Message, Warning, Critical). Defaults to Message.
			*/
			/**********************************************************************************/
			void log(std::string const& message, LogType type = LogType::Message);

			/**********************************************************************************/
			/*!
			\brief
				Sets the log level of the console.

			\param[in] level (LogLevel)
				The desired log level (All, WarningsOnly, IgnoreAll).
			*/
			/**********************************************************************************/
			void setLogLevel(LogLevel level);

			/**********************************************************************************/
			/*!
			\brief
				Generates a crash report with the provided error message.

			\param[in] errorMessage (std::string const&)
				The error message to include in the crash report.
			*/
			/**********************************************************************************/
			void generateCrashReport(std::string const& errorMessage);

			/**********************************************************************************/
			/*!
			\brief
				Handles an exception by logging the error and generating a crash report.

			\param[in] exception (std::exception const&)
				The exception to handle.
			*/
			/**********************************************************************************/
			void handleError(std::exception const& exception);

			/**********************************************************************************/
			/*!
			\brief
				Terminates the console and releases resources.
			*/
			/**********************************************************************************/
			void terminate();

		private:
			// Pointer to the console output file stream
			FILE* consoleOutput;
			// Current logging level for the console
			LogLevel currentLevel;
	};
}
#endif