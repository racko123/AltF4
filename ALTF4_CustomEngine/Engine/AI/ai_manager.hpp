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
#include "../../Precompiled/pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{
    // Represents a node in the search space
    class Node {
    public:
        Vector2D pos; // Position of the node
        float distance, absdistance; // distance = cost to start, absdistance = heuristic to goal
        Node* parent; // Pointer to the parent node in the path

        Node(Vector2D p); // Constructor to initialize the node with a position
        ~Node(); // Destructor to clean up resources
    };

    // Comparison class for priority queue sorting based on cost
    class CompareF {
    public:
        bool operator()(Node* a, Node* b); // Overloaded operator for comparing nodes
    };

    // Manages AI-related operations like pathfinding
    class AIManager {
    public:
        AIManager(); // Constructor to initialize the AI manager
        float CalculateDistance(Node* a, Node* b); // Calculates the distance between two nodes
        std::vector<Vector2D> ReconstructPath(Node* current); // Reconstructs the path from the goal to the start
        std::vector<Vector2D> AStar(Vector2D start, Vector2D goal); // Performs A* pathfinding
        void MoveObject(); // Moves an object along the calculated path

    private:
        std::vector<std::vector<int>> grid; // Grid representation of the environment
    };
}

#endif // __AI_MANAGER__ 