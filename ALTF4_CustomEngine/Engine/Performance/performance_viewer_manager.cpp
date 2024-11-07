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
			{"GraphicsSystem", IM_COL32(255, 0, 0, 255)},	// Red
			{"TransformSystem", IM_COL32(0, 255, 0, 255)},	// Green
			{"PhysicsSystem", IM_COL32(0, 0, 255, 255)},// Blue
			{"CollisionSystem", IM_COL32(255, 255, 0, 255)},// Yellow
			{"LogicSystem", IM_COL32(0, 255, 255, 255)},// Cyan
			{"TimerSystem", IM_COL32(255, 0, 255, 255)},// Magenta
			{"AudioSystem", IM_COL32(255, 165, 0, 255)},// Orange
			{"AnimationSystem", IM_COL32(128, 0, 128, 255)},// Purple
			{"CameraSystem", IM_COL32(105, 105, 105, 255)} //Dark Gray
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
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.f, .0f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(1.f, .0f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(1.f, .0f, .0f, 1.f);
					}

					else if (it.first == "TransformSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.0f, 1.f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.0f, 1.f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.0f, 1.f, .0f, 1.f);
					}

					else if (it.first == "PhysicsSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.0f, .0f, 1.f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.0f, .0f, 1.f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.0f, .0f, 1.f, 1.f);
					}

					else if (it.first == "CollisionSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.f, 1.f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(1.f, 1.f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(1.f, 1.f, .0f, 1.f);
					}

					else if (it.first == "LogicSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.0f, 1.f, 1.f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.0f, 1.f, 1.f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.0f, 1.f, 1.f, 1.f);
					}

					else if (it.first == "TimerSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.f, .0f, 1.f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(1.f, .0f, 1.f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(1.f, .0f, 1.f, 1.f);
					}

					else if (it.first == "AudioSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(1.f, .647f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(1.f, .647f, .0f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(1.f, .647f, .0f, 1.f);
					}

					else if (it.first == "AnimationSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.5f, .0f, .5f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.5f, .0f, .5f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.5f, .0f, .5f, 1.f);
					}

					else if (it.first == "CameraSystem")
					{
						ImGui::GetStyle().Colors[ImGuiCol_FrameBg] = ImVec4(.412f, .412f, .412f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgHovered] = ImVec4(.412f, .412f, .412f, 1.f);
						ImGui::GetStyle().Colors[ImGuiCol_FrameBgActive] = ImVec4(.412f, .412f, .412f, 1.f);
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
			ImGui::Text("%-20s: %.3f ms", "Total Time Taken", .0f);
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

				std::snprintf(format,
					sizeof(format),
					"%-20s: ",
					it.first.c_str());
				str += std::string(format);

				std::snprintf(format,
					sizeof(format),
					"%.3f ms, ",
					displayValue_[it.first]);
				str += std::string(format);

				std::snprintf(format,
					sizeof(format),
					"%.2f%%",
					CalculatePercent(displayTotalTime_, displayValue_[it.first]));
				str += std::string(format);

				ImGui::TextUnformatted(str.c_str());
				ImGui::ProgressBar(CalculatePercent(displayTotalTime_, displayValue_[it.first]) / 100.f);
				ImGui::Spacing();
			}
		}
	}

	void PerformanceViewer::DrawGraph()
	{
		float maxVal{}, scaleX{}, scaleY{};
		ImVec2 p1{}, p2{};
		ImDrawList* drawList = ImGui::GetWindowDrawList();
		ImVec2 graphPos = ImGui::GetCursorScreenPos();  // Get starting position
		ImVec2 graphSize = ImVec2(300, 100);		// Define graph size

		// Draw the background frame
		ImU32 bgColor = IM_COL32(50, 50, 50, 255);  // Dark gray background color

		drawList->AddRectFilled(graphPos,
			ImVec2(graphPos.x + graphSize.x, graphPos.y + graphSize.y),
			bgColor);

		drawList->AddRect(graphPos,
			ImVec2(graphPos.x + graphSize.x, graphPos.y + graphSize.y),
			IM_COL32(100, 100, 100, 255));			// White border

		// Calculate scaling factors
		maxVal = GetMaxValue(displayTotalTime_);	// Maximum Y-axis value for scaling
		scaleX = graphSize.x / 100.f;				// X scaling
		scaleY = graphSize.y / maxVal;				// Y scaling

		DrawLineNumber(maxVal, scaleY, graphPos, graphSize, drawList);

		for (int i = 1; i < displayGraph_.size(); ++i)
		{
			for (const auto& it : viewSystem_)
			{
				if (it.second)
				{
					p1 = ImVec2(graphPos.x + i * scaleX,
						graphPos.y + (maxVal - displayGraph_[i - 1][it.first]) * scaleY);

					p2 = ImVec2(graphPos.x + (i + 1) * scaleX,
						graphPos.y + (maxVal - displayGraph_[i][it.first]) * scaleY);

					drawList->AddLine(p1, p2, colorMap[it.first], 2.f);
				}
			}
		}
	}

	void PerformanceViewer::DrawLineNumber(float maxval, float scale, ImVec2 pos, ImVec2 size, ImDrawList* drawlist)
	{
		float linenum{ .1f };

		std::vector<float> test = GenerateDescendingPattern(.5f, 25.f);
		std::vector<float> test2 = GenerateDescendingPattern(.2f, 10.f);
		// Draw horizontal lines at every 0.1 increment of Y

		for (size_t i{}; i < test.size(); i++) 
		{
			if (maxval > test[i]) 
			{
				linenum = test2[i];
				break;
			}
		}

		for (float y = linenum; y <= maxval; y += linenum)
		{
			char format[50];
			std::string str{};

			// Calculate the Y position on the graph
			float yPos = pos.y + (maxval - y) * scale; // Invert Y position since ImGui's origin is at the top-left

			// Draw the horizontal line
			ImVec2 p1 = ImVec2(pos.x, yPos);
			ImVec2 p2 = ImVec2(pos.x + size.x, yPos);
			drawlist->AddLine(p1, p2, IM_COL32(100, 100, 100, 255), 1.f); // Adjust color and thickness as needed

			// Draw the text to the right of the line
			std::snprintf(format,
				sizeof(format),
				"%.2f ms",
				y);
			str += std::string(format);
			drawlist->AddText(ImVec2(pos.x + size.x + 5, yPos - 7), IM_COL32(255, 255, 255, 255), str.c_str());
			// Adjust the Y position of the text to center it vertically relative to the line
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
		systemPerf_[name] = static_cast<float>(glfwGetTime()) * 1000.f;
	}

	void PerformanceViewer::EndTimer(std::string name)
	{
		float time = static_cast<float>(glfwGetTime()) * 1000.f;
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
			return 0.f;
		}
		else
		{
			return (systime / totaltime.back()) * 100.f;
		}
	}

	float PerformanceViewer::GetMaxValue(const std::vector<float>& data)
	{
		// Check if the vector is empty to avoid invalid iterator dereferencing
		if (data.empty()) 
		{
			return 0.f;  // Return a default value (like 0.0f) if the vector is empty
		}

		// Use std::max_element to find the maximum value
		return *std::max_element(data.begin(), data.end());
	}

	std::vector<float> PerformanceViewer::GenerateDescendingPattern(float end, float start)
	{
		std::vector<float> values;
		float current = start;

		while (current >= end) 
		{
			values.push_back(current);
			current /= 2.0f;  // Divide by 2

			if (current >= end) 
			{  // Ensure we stay within the range
				values.push_back(current);
			}

			if (current == 1.f) 
			{
				current /= 2.f;
			}

			else 
			{
				current /= 2.5f;  // Then divide by 2.5 to continue the pattern
			}

		}

		// Ensure values are unique and in descending order
		std::sort(values.begin(), values.end(), std::greater<float>());
		values.erase(std::unique(values.begin(), values.end()), values.end());

		return values;
	}
}