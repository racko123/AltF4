/*= ====================================================================================== =//
| All content © 2024 / 2025 DigiPen Institute of Technology Singapore.All rights reserved. |
//========================================================================================/
/*!
\file       performance_viewer_manager.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file includes function definitions for the performance viewer manager class.
\log        14/10/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "performance_viewer_manager.hpp"

//===================//
//  DEFINITIONS
//===================//
namespace Engine
{
	void PerformanceViewer::drawPerfViewer()
	{
		static std::unordered_map<std::string, float> display{};
		ImGuiIO& io = ImGui::GetIO();
		static float timer{}, displayTime{};
		timer += io.DeltaTime;

		if (timer > 1.0f) {
			for (auto it : systemPerf_) {
				display[it.first] = it.second;
				displayTime = calculateTotalTime();
			}
			timer = 0;
		}

		ImGui::Begin("Diagnostics");

		ImGui::Text("%-20s: %.3fms", "Total Time Taken", displayTime);

		if (display["GraphicsSystem"] != 0.0) {
			ImGui::Text("%-20s: %.3fms, %.2f%%", "Graphic System", display["GraphicsSystem"], calculatePercent(displayTime, display["GraphicsSystem"]));
		}

		if (display["TransformSystem"] != 0.0) {
			ImGui::Text("%-20s: %.3fms, %.2f%%", "Transform System", display["TransformSystem"], calculatePercent(displayTime, display["TransformSystem"]));
		}

		if (display["PhysicsSystem"] != 0.0) {
			ImGui::Text("%-20s: %.3fms, %.2f%%", "Physics System", display["PhysicsSystem"], calculatePercent(displayTime, display["PhysicsSystem"]));
		}

		if (display["CollisionSystem"] != 0.0) {
			ImGui::Text("%-20s: %.3fms, %.2f%%", "Collision System", display["CollisionSystem"], calculatePercent(displayTime, display["CollisionSystem"]));
		}

		if (display["LogicSystem"] != 0.0) {
			ImGui::Text("%-20s: %.3fms, %.2f%%", "Logic System", display["LogicSystem"], calculatePercent(displayTime, display["LogicSystem"]));
		}
		ImGui::End();
	}

	void PerformanceViewer::startTimer(std::string name)
	{
		systemPerf_[name] = static_cast<float>(glfwGetTime()) * 1000.0f;
	}

	void PerformanceViewer::endTimer(std::string name)
	{
		float time = static_cast<float>(glfwGetTime()) * 1000.0f;
		systemPerf_[name] = time - systemPerf_[name];
	}

	float PerformanceViewer::calculateTotalTime()
	{
		float totalTime{};
		for (auto it : systemPerf_) {
			totalTime += it.second;
		}
		return totalTime;
	}

	float PerformanceViewer::calculatePercent(float totaltime, float systime)
	{
		return (systime / totaltime) * 100.f;
	}
}