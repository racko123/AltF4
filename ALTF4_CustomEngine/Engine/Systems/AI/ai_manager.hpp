/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       ai_manager.hpp
\author     Briant Toh Yuan Cheng (briantyuancheng.toh@digipen.edu)
\brief      This file contains the declaration for the AI Manager. This system will
			handle the enemy behaviours.
\log        18/11/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __AI_MANAGER__ 
#define __AI_MANAGER__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"

#include "ai_component.hpp"
#include <queue>
//===================//
//  DECLARATIONS
//===================//

namespace Engine
{

	class Node {
	public:
		Vector2D pos;
		float distance, absdistance;  // distance = cost to start, absdist = heuristic to goal
		Node* parent;
		Node(Vector2D p);
		~Node();
	};

	class CompareF {
	public:
		bool operator()(Node* a, Node* b);
	};

	class AIManager {
	public:
		AIManager();
		float CalculateDistance(Node* a, Node* b);
		std::vector<Vector2D> ReconstructPath(Node* current);
		std::vector<Vector2D> AStar(Vector2D start, Vector2D goal);
		void MoveObject();
	private:

		std::vector<std::vector<int>> grid;
	};
}

#endif // __AI_MANAGER__ 