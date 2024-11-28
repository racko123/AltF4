/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       ai_manager.cpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file contains the definitions for the AI Manager. This system will
			handle the enemy behaviours.
\log        18/11/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "ai_manager.hpp"


//===================//
//  DEFINITION
//===================//
namespace Engine
{
	Node::Node(Vector2D p) :pos(p), distance(.0f), absdistance(.0f), parent(nullptr)
	{
	}

	Node::~Node()
	{
		parent = nullptr;
	}

	float AIManager::CalculateDistance(Node* a, Node* b) {
		return ComputeDistance(a->pos, b->pos);
	}

	bool CompareF::operator()(Node* a, Node* b)
	{
		return (a->distance + a->absdistance) > (b->distance + b->absdistance);
	}

	std::vector<Vector2D> AIManager::reconstructPath(Node* current) {
		std::vector<Vector2D> path;
		while (current) {
			path.emplace_back(current->pos.x, current->pos.y);
			current = current->parent;
		}
		reverse(path.begin(), path.end());
		return path;
	}

	std::vector<Vector2D> AIManager::aStar(std::vector<std::vector<int>>& grid, Vector2D start, Vector2D goal) {
		int rows = static_cast<int>(grid.size()), cols = static_cast<int>(grid[0].size());

		// Priority queue for open set
		std::priority_queue<Node*, std::vector<Node*>, CompareF> openSet;

		// Map for visited nodes (closed set)
		std::unordered_map<int, Node*> closedSet;

		// Create start and goal nodes
		Node* startNode = new Node(start);
		Node* goalNode = new Node(goal);

		startNode->absdistance = CalculateDistance(startNode, goalNode);
		openSet.push(startNode);

		while (!openSet.empty()) {
			Node* current = openSet.top();
			openSet.pop();

			// If goal is reached, reconstruct the path
			if (current->pos.x == goalNode->pos.x && current->pos.y == goalNode->pos.y) {
				return reconstructPath(current);
			}

			int id = static_cast<int>(current->pos.y * cols + current->pos.x); // Unique ID for the node (column-major representation)
			closedSet[id] = current;

			// Explore neighbors
			std::vector<Vector2D> directions = { {0, 1}, {1, 0}, {0, -1}, {-1, 0} }; // Right, Down, Left, Up
			for (auto& dir : directions) {
				Vector2D neighborPos = current->pos + dir;
				int x = static_cast<int>(neighborPos.x);
				int y = static_cast<int>(neighborPos.y);
				if (neighborPos.x < 0 || neighborPos.x >= cols || neighborPos.y < 0 || neighborPos.y >= rows || grid[y][x] == 1) {
					continue; // Skip out-of-bounds or blocked cells
				}

				Node* neighbor = new Node(neighborPos);
				int nid = static_cast<int>(neighborPos.y) * cols + static_cast<int>(neighborPos.x);

				if (closedSet.find(nid) != closedSet.end()) continue;

				float tentativeG = current->distance + 1; // Assuming uniform cost
				if (tentativeG < neighbor->distance || neighbor->parent == nullptr) {
					neighbor->distance = tentativeG;
					neighbor->absdistance = CalculateDistance(neighbor, goalNode);
					neighbor->parent = current;
					openSet.push(neighbor);
				}
			}
		}

		return {}; // No path found
	}
}