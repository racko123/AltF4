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
	PerformanceViewer::PerformanceViewer() :displayMethod_{ DisplayMethod::Value }
	{
		viewSystem_["test"] = false;
		viewSystem_["test again"] = false;
	}

	void PerformanceViewer::DrawPerfViewer()
	{
		ImGuiIO& io = ImGui::GetIO();
		static float timer{};
		timer += io.DeltaTime;

		if (timer > 1.0f)
		{
			if (displayGraph_.size() >= 100) {
				displayGraph_.erase(displayGraph_.begin());
			}

			if (displayTotalTime_.size() >= 100) {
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

			if (ImGui::BeginMenu("View Systems")) {
				for (auto& it : viewSystem_) {
					ImGui::Checkbox(it.first.c_str(), &it.second);
				}
				ImGui::EndMenu();
			}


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
		if (displayTotalTime_.empty()) {
			ImGui::Text("%-20s: %.3f ms", "Total Time Taken", 0.0f);
			ImGui::Spacing();
		}
		else {
			ImGui::Text("%-20s: %.3f ms", "Total Time Taken", displayTotalTime_.back());
			ImGui::Spacing();
		}

		if (displayValue_["GraphicsSystem"] != 0.0f)
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Graphic System", displayValue_["GraphicsSystem"], CalculatePercent(displayTotalTime_, displayValue_["GraphicsSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["GraphicsSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["TransformSystem"] != 0.0f)
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Transform System", displayValue_["TransformSystem"], CalculatePercent(displayTotalTime_, displayValue_["TransformSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["TransformSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["PhysicsSystem"] != 0.0f)
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Physics System", displayValue_["PhysicsSystem"], CalculatePercent(displayTotalTime_, displayValue_["PhysicsSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["PhysicsSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["CollisionSystem"] != 0.0f)
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Collision System", displayValue_["CollisionSystem"], CalculatePercent(displayTotalTime_, displayValue_["CollisionSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["CollisionSystem"]) / 100.0f);
			ImGui::Spacing();
		}

		if (displayValue_["LogicSystem"] != 0.0f)
		{
			ImGui::Text("%-20s: %.3f ms, %.2f%%", "Logic System", displayValue_["LogicSystem"], CalculatePercent(displayTotalTime_, displayValue_["LogicSystem"]));
			ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_["LogicSystem"]) / 100.0f);
			ImGui::Spacing();
		}
	}

	void PerformanceViewer::DrawGraph()
	{
		ImDrawList* drawList = ImGui::GetWindowDrawList();
		ImVec2 graphPos = ImGui::GetCursorScreenPos();  // Get starting position
		ImVec2 graphSize = ImVec2(300, 100);  // Define graph size
		// Draw the background frame
		ImU32 bgColor = IM_COL32(50, 50, 50, 255);  // Dark gray background color
		drawList->AddRectFilled(graphPos, ImVec2(graphPos.x + graphSize.x, graphPos.y + graphSize.y), bgColor);
		drawList->AddRect(graphPos, ImVec2(graphPos.x + graphSize.x, graphPos.y + graphSize.y), IM_COL32(100, 100, 100, 255));  // White border
		// Calculate scaling factors
		float maxVal = GetMaxValue(displayTotalTime_);  // Maximum Y-axis value for scaling
		float scaleX = graphSize.x / 100;  // X scaling
		float scaleY = graphSize.y / maxVal;             // Y scaling

		for (int i = 1; i < displayGraph_.size(); ++i) {

			ImVec2 p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["GraphicsSystem"]) * scaleY);
			ImVec2 p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["GraphicsSystem"]) * scaleY);
			drawList->AddLine(p1, p2, IM_COL32(255, 0, 0, 255), 2.0f);

			p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["TransformSystem"]) * scaleY);
			p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["TransformSystem"]) * scaleY);
			drawList->AddLine(p1, p2, IM_COL32(255, 255, 0, 255), 2.0f);

			p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["PhysicsSystem"]) * scaleY);
			p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["PhysicsSystem"]) * scaleY);
			drawList->AddLine(p1, p2, IM_COL32(255, 255, 255, 255), 2.0f);

			p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["CollisionSystem"]) * scaleY);
			p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["CollisionSystem"]) * scaleY);
			drawList->AddLine(p1, p2, IM_COL32(0, 255, 0, 255), 2.0f);

			p1 = ImVec2(graphPos.x + i * scaleX, graphPos.y + (maxVal - displayGraph_[i - 1]["LogicSystem"]) * scaleY);
			p2 = ImVec2(graphPos.x + (i + 1) * scaleX, graphPos.y + (maxVal - displayGraph_[i]["LogicSystem"]) * scaleY);
			drawList->AddLine(p1, p2, IM_COL32(0, 255, 255, 255), 2.0f);
		}
	}

	void PerformanceViewer::ResetContainers()
	{
		for (auto& it : systemPerf_) 
		{
			displayValue_[it.first] = .0f;
		}

		displayGraph_.clear();
		displayTotalTime_.clear();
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
		for (auto& it : systemPerf_) {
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
}