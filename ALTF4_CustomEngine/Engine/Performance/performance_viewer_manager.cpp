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
	PerformanceViewer::PerformanceViewer() :displayMethod_{ DisplayMethod::Value }, resetCalled{ false }
	{
		colorMap = {
			{"GraphicsSystem", IM_COL32(255, 0, 0, 255)},      // Red
			{"TransformSystem", IM_COL32(255, 255, 0, 255)},   // Yellow
			{"PhysicsSystem", IM_COL32(255, 255, 255, 255)},   // White
			{"CollisionSystem", IM_COL32(0, 255, 0, 255)},     // Green
			{"LogicSystem", IM_COL32(0, 255, 255, 255)}        // Cyan
		};
	}

	void PerformanceViewer::DrawPerformanceViewer()
	{
		UpdateDisplay(1.f);

		ImGui::Begin("Diagnostics");
		ImGui::BeginTabBar("Diagnostics");

		if (ImGui::BeginTabItem("Performance Viewer"))
		{
			if (ImGui::Button("Display Value"))
			{
				displayMethod_ = DisplayMethod::Value;
			}

			ImGui::SameLine();

			if (ImGui::Button("Display Graph"))
			{
				displayMethod_ = DisplayMethod::Graph;
			}

			if (ImGui::BeginMenu("View Systems"))
			{
				for (auto& it : viewSystem_)
				{
					if (it.first == "GraphicsSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.f, .0f, .0f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(1.f, .0f, .0f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(1.f, .0f, .0f, 1.0f);
					}

					else if (it.first == "TransformSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.f, 1.f, .0f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(1.f, 1.f, .0f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(1.f, 1.f, .0f, 1.0f);
					}

					else if (it.first == "PhysicsSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.f, 1.f, 1.f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(1.f, 1.f, 1.f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(1.f, 1.f, 1.f, 1.0f);
					}

					else if (it.first == "CollisionSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.0f, 1.f, .0f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.0f, 1.f, .0f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.0f, 1.f, .0f, 1.0f);
					}

					else if (it.first == "LogicSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.0f, 1.f, 1.f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.0f, 1.f, 1.f, 1.0f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.0f, 1.f, 1.f, 1.0f);
					}

					ImGui::Checkbox(it.first.c_str(), &it.second);
				}

				ImGui::EndMenu();
			}

			ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.16f, 0.29f, .48f, .54f);
			ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.16f, 0.29f, .48f, .54f);
			ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.16f, 0.29f, .48f, .54f);

			DrawDisplayType(displayMethod_);

			ImGui::EndTabItem();
		}

		ImGui::EndTabBar();
		ImGui::End();
	}

	void PerformanceViewer::DrawDisplayType(DisplayMethod display)
	{
		switch (display)
		{
		case Engine::DisplayMethod::Value:
			DrawValue();
			return;

		case Engine::DisplayMethod::Graph:
			DrawGraph();
			return;

		default:
			return;
		}
	}

	void PerformanceViewer::DrawValue()
	{
		if (displayTotalTime_.empty())
		{
			ImGui::Text("%-20s: %.3f ms", "Total Time Taken", 0.0f);
			ImGui::Spacing();
		}
		else
		{
			ImGui::Text("%-20s: %.3f ms", "Total Time Taken", displayTotalTime_.back());
			ImGui::Spacing();
		}

		for (const auto& it : displayValue_)
		{
			if (displayValue_[it.first] != 0.0f && viewSystem_[it.first])
			{
				char format[50];
				std::string str{};
				std::snprintf(format, sizeof(format), "%-20s: ", it.first.c_str());
				str += std::string(format);
				std::snprintf(format, sizeof(format), "%.3f ms, ", displayValue_[it.first]);
				str += std::string(format);
				std::snprintf(format, sizeof(format), "%.2f%%", CalculatePercent(displayTotalTime_, displayValue_[it.first]));
				str += std::string(format);
				ImGui::TextUnformatted(str.c_str());
				ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_[it.first]) / 100.0f);
				ImGui::Spacing();
			}
		}

		/*if (displayValue_["GraphicsSystem"] != 0.0f && viewSystem_["GraphicsSystem"])
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Graphic System", displayValue_["GraphicsSystem"], CalculatePercent(displayTotalTime_, displayValue_["GraphicsSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["GraphicsSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["TransformSystem"] != 0.0f && viewSystem_["TransformSystem"])
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Transform System", displayValue_["TransformSystem"], CalculatePercent(displayTotalTime_, displayValue_["TransformSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["TransformSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["PhysicsSystem"] != 0.0f && viewSystem_["PhysicsSystem"])
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Physics System", displayValue_["PhysicsSystem"], CalculatePercent(displayTotalTime_, displayValue_["PhysicsSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["PhysicsSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["CollisionSystem"] != 0.0f && viewSystem_["CollisionSystem"])
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Collision System", displayValue_["CollisionSystem"], CalculatePercent(displayTotalTime_, displayValue_["CollisionSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["CollisionSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["LogicSystem"] != 0.0f && viewSystem_["LogicSystem"])
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Logic System", displayValue_["LogicSystem"], CalculatePercent(displayTotalTime_, displayValue_["LogicSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["LogicSystem"]) / 100.0f);
			ImGui::Spacing();
		}*/
	}

	void PerformanceViewer::DrawGraph()
	{
		ImVec2 p1{}, p2{};
		ImDrawList* drawList = ImGui::GetWindowDrawList();
		ImVec2 graphPos = ImGui::GetCursorScreenPos();  // Get starting position
		ImVec2 graphSize = ImVec2(300, 100);  // Define graph size

		// Draw the background frame
		ImU32 bgColor = IM_COL32(50, 50, 50, 255);  // Dark gray background color
		drawList->AddRectFilled(graphPos, ImVec2(graphPos.x + graphSize.x, graphPos.y + graphSize.y), bgColor);
		drawList->AddRect(graphPos,
			ImVec2(graphPos.x + graphSize.x, graphPos.y + graphSize.y),
			IM_COL32(100, 100, 100, 255));  // White border

		// Calculate scaling factors
		float maxVal = GetMaxValue(displayTotalTime_);  // Maximum Y-axis value for scaling
		float scaleX = graphSize.x / 100.f;  // X scaling
		float scaleY = graphSize.y / maxVal;             // Y scaling

		for (int i = 1; i < displayGraph_.size(); ++i)
		{
			for (const auto& it : viewSystem_)
			{
				if (it.second) {
					p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1][it.first]) * scaleY);
					p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i][it.first]) * scaleY);
					drawList->AddLine(p1, p2, colorMap[it.first], 2.0f);
				}
			}
			/*if (viewSystem_["GraphicsSystem"])
			{
				p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["GraphicsSystem"]) * scaleY);
				p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["GraphicsSystem"]) * scaleY);
				drawList->AddLine(p1, p2, IM_COL32(255, 0, 0, 255), 2.0f);
			}

			if (viewSystem_["TransformSystem"])
			{
				p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["TransformSystem"]) * scaleY);
				p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["TransformSystem"]) * scaleY);
				drawList->AddLine(p1, p2, IM_COL32(255, 255, 0, 255), 2.0f);
			}

			if (viewSystem_["PhysicsSystem"])
			{
				p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["PhysicsSystem"]) * scaleY);
				p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["PhysicsSystem"]) * scaleY);
				drawList->AddLine(p1, p2, IM_COL32(255, 255, 255, 255), 2.0f);
			}

			if (viewSystem_["CollisionSystem"])
			{
				p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["CollisionSystem"]) * scaleY);
				p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["CollisionSystem"]) * scaleY);
				drawList->AddLine(p1, p2, IM_COL32(0, 255, 0, 255), 2.0f);
			}

			if (viewSystem_["LogicSystem"])
			{
				p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["LogicSystem"]) * scaleY);
				p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["LogicSystem"]) * scaleY);
				drawList->AddLine(p1, p2, IM_COL32(0, 255, 255, 255), 2.0f);
			}*/
		}
	}

	void PerformanceViewer::ResetContainers()
	{
		for (auto& it : systemPerf_)
		{
			displayValue_[it.first] = .0f;
			it.second = .0f;
		}

		displayGraph_.clear();
		displayTotalTime_.clear();
	}

	void PerformanceViewer::InitialiseView(std::string name)
	{
		viewSystem_[name] = true;
	}

	void PerformanceViewer::UpdateDisplay(float time)
	{
		ImGuiIO& io = ImGui::GetIO();
		static float timer{};
		timer += io.DeltaTime;

		if (timer > time)
		{
			if (displayGraph_.size() >= MAX_HISTORY)
			{
				displayGraph_.erase(displayGraph_.begin());
			}

			if (displayTotalTime_.size() >= MAX_HISTORY)
			{
				displayTotalTime_.erase(displayTotalTime_.begin());
			}

			displayGraph_.push_back(systemPerf_);

			for (const auto& it : systemPerf_)
			{
				displayValue_[it.first] = it.second;
				displayTotalTime_.push_back(CalculateTotalTime());
			}
			timer = 0;
		}
	}

	void PerformanceViewer::StartTimer(std::string name)
	{
		systemPerf_[name] = static_cast<float>(glfwGetTime()) * 1000.0f;
	}

	void PerformanceViewer::EndTimer(std::string name)
	{
		float time = static_cast<float>(glfwGetTime()) * 1000.0f;
		systemPerf_[name] = time - systemPerf_[name];
	}

	float PerformanceViewer::CalculateTotalTime()
	{
		float totalTime{};
		for (auto& it : systemPerf_)
		{
			totalTime += it.second;
		}
		return totalTime;
	}

	float PerformanceViewer::CalculatePercent(const std::vector<float>& totaltime, float systime)
	{
		if (totaltime.empty())
		{
			return 0.0f;
		}
		else
		{
			return (systime / totaltime.back()) * 100.f;
		}
	}

	float PerformanceViewer::GetMaxValue(const std::vector<float>& data)
	{
		// Check if the vector is empty to avoid invalid iterator dereferencing
		if (data.empty()) {
			return 0.0f;  // Return a default value (like 0.0f) if the vector is empty
		}

		// Use std::max_element to find the maximum value
		return *std::max_element(data.begin(), data.end());
	}
}