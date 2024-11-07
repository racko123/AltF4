/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       performance_viewer_manager.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function declarations for the performance viewer manager class.
\log        14/10/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __PERFORMANCE_VIEWER_MANAGER__ 
#define __PERFORMANCE_VIEWER_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATION
//===================//
#define MAX_HISTORY 100

namespace Engine
{

	// A list of identifiers of Display Methods available to the user
	enum class DisplayMethod : char
	{
		Value,
		Graph
	};

	class PerformanceViewer
	{
	public:

		// Initialises some values of the class (Those not alr done by the system)
		PerformanceViewer();

		// Draws the performance viewer part of the diagnostics page
		void DrawPerformanceViewer();

		// Switch case to decide which method to display the values
		void DrawDisplayType(DisplayMethod display);

		// Draws the performance of each system in Value format
		void DrawValue();

		// Draws the performance of each system in Graphical format
		void DrawGraph();

		// Draws the line numbers for the user to estimate the values of the system on the graph
		void DrawLineNumber(float maxval, float scale, ImVec2 pos, ImVec2 size, ImDrawList* drawlist);

		// Resets the recorded performance values (Based on GameState in core_editor)
		void ResetContainers();

		// Called to initialise the viewSystem with the names of all current systems
		void InitialiseView(std::string name);

		// Updates the display value based on the timer given (Prob leave as 1s)
		void UpdateDisplay(float time);

		// Starts counting the time taken for the system using the name given
		void StartTimer(std::string name);

		// Ends the timer for the system using the name given
		void EndTimer(std::string name);

		// Calculates the total time taken by all the systems
		float CalculateTotalTime();

		// Calculates the percentage of time taken by each system
		float CalculatePercent(const std::vector<float>& totaltime, float systime);

		// Use only if plotting overlayed graph
		float GetMaxValue(const std::vector<float>& data);

		std::vector<float> GenerateDescendingPattern(float end, float start);

		// Variables
		// Check to see if ResetContainers() has been called
		bool resetCalled;

	private:
		// Stores all the systems performance time under their name
		std::unordered_map<std::string, float> systemPerf_;

		// Stores all the systems performance time under their name, Updated periodically
		std::unordered_map<std::string, float> displayValue_;

		// Check to allow User to select which system they want to view
		std::unordered_map<std::string, bool> viewSystem_;

		// Map of each system's color display on the graph and checkbox
		std::unordered_map<std::string, ImU32> colorMap;

		// Historical Data of each system and their performance to be drawn (Limited by MAX_HISTORY)
		std::vector<std::unordered_map<std::string, float>> displayGraph_;

		// Total Time taken for every system to execute (Limited by MAX_HISTORY)
		std::vector<float> displayTotalTime_;

		// Contains the display method of the systems
		DisplayMethod displayMethod_;
	};
}

#endif