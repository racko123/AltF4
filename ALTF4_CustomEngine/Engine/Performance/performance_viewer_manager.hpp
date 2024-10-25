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
namespace Engine
{

	// A list of identifiers to call any system functions implemented in the interface. 
	enum class DisplayMethod : char
	{
		Value,
		Graph
	};

	class PerformanceViewer 
	{
	public:

		PerformanceViewer();

		// Draws the performance viewer part of the diagnostics page
		void DrawPerfViewer();

		void DrawDisplayType(DisplayMethod display);

		void DrawValue();

		void DrawGraph();

		void ResetContainers();

		// Starts counting the time taken for the system using the name given
		void StartTimer(std::string name);

		// Ends the timer for the system using the name given
		void EndTimer(std::string name);

		// Calculates the total time taken by all the systems
		float CalculateTotalTime();

		// Calculates the percentage of time taken by each system
		float CalculatePercent(const std::vector<float>& totaltime, float systime);

		// Use only if plotting overlayed graph
		float GetMaxValue(const std::vector<float>& data) {
			// Check if the vector is empty to avoid invalid iterator dereferencing
			if (data.empty()) {
				return 0.0f;  // Return a default value (like 0.0f) if the vector is empty
			}

			// Use std::max_element to find the maximum value
			return *std::max_element(data.begin(), data.end());
		}

	private:
		// Stores all the systems performance time under their name
		std::unordered_map<std::string, float> systemPerf_;

		std::unordered_map<std::string, float> displayValue_;

		std::unordered_map<std::string, bool> viewSystem_;

		std::vector<std::unordered_map<std::string, float>> displayGraph_;

		std::vector<float> displayTotalTime_;

		DisplayMethod displayMethod_;

		bool Reset;
	};
}

#endif