/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function declarations for collision checks between objects.
\log        13/09/24 - Created file
*/
//========================================================================================//


// Header Guard
#ifndef __COLLISION__ 
#define __COLLISION__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../../../Precompiled/pch.hpp"
#include "../../../Precompiled/Math/vector2d.hpp"

//===================//
//  DECLARATIONS
//===================//

class AABB
{

	public:

		// Default constructor
		AABB() : min(0, 0), max(0, 0) {}

		// Constructor with min and max points
		AABB(const Vector2D& minPoint, const Vector2D& maxPoint) : min(minPoint), max(maxPoint) {}

		// Copy constructor
		AABB(const AABB& other) : min(other.min), max(other.max) {}

		// Destructor
		~AABB() = default;

		// Method to calculate the width of the Axis Align Bounding Box
		float GetWidth() const { return max.x - min.x; }

		// Method to calculate the height of the Axis Align Bounding Box
		float GetHeight() const { return max.y - min.y; }

		Vector2D min;		// minimum point of Axis Align Bounding Box (bottom left)
		Vector2D max;		// maximum point of Axis Align Bounding Box (top right)

};

class Line
{

	public:

		// Default constructor
		Line() : start(0, 0), end(0, 0) {}

		// Constructor with start and end points
		Line(const Vector2D& startPoint, const Vector2D& endPoint) : start(startPoint), end(endPoint) {}

		// Copy constructor
		Line(const Line& other) : start(other.start), end(other.end) {}

		// Destructor
		~Line() = default;

		// Calculate line length
		float GetLength() const { return ComputeLength(end - start); }

		// Calculate line direction vector
		void GetDirection(Vector2D& direction) const
		{
			Vector2D dirVector = end - start;
			NormalizeVector(dirVector, direction);
		}

		// Member variables
		Vector2D start;             // Start point of the line
		Vector2D end;               // End point of the line
};

// Check if there is a collision intersection between rectangle A and rectangle B
bool CheckAABBCollision(const AABB& aabb1,							// Axis Align Bounding Box 1
						const Vector2D& vel1,						// velocity of AABB 1
						const AABB& aabb2,							// Axis Aligh Bounding Box 2
						const Vector2D& vel2,						// velocity of AABB 2
						float& firstTimeOfCollision);				// first time of collision

// Check if a point is within Axis Align Bounding Box
bool IsPointWithinAABB(const Vector2D& point, const Vector2D& bottomLeft_, const Vector2D& topRight_);


// Get closest point on Axis Align Bounding Box
Vector2D GetClosestPointOnAABB(const Vector2D& point, const AABB& aabb);

// Building a Line segment
void BuildLineSegment(Line& lineSegment,							//Line segment reference
				      const Vector2D& start,						//Point P0 - input
					  const Vector2D& end);							//Point P1 - input

// Check if a line intersects with an AABB
bool CheckCollisionAABBLine(const AABB& aabb,						// Axis Align Bounding Box
						   const Vector2D& aabbVelocity,			// velocity of AABB
						   const Line& line,						// Line segment
						   Vector2D& intersectionPoint,				// Intersection point
						   Vector2D& normalAtCollision,				// Normal vector at collision
						   float& intersectionTime,					// Intersection time ti
						   bool checkLineEdges = true);				// Check collision with line edges

// Check collision between moving AABB and line edge
bool CheckMovingAABBToLineEdge(bool withinBothLines,                // Flag for Axis Align Bounding Box between parallel offset lines
							   const AABB& aabb,                    // Axis Align Bounding Box data
							   const Vector2D& aabbEnd,             // End Axis Align Bounding Box position
							   const Line& line,                    // Line segment
							   Vector2D& intersectionPt,            // Intersection point
						   	   Vector2D& normalAtCollision,         // Normal vector at collision
							   float& intersectionTime);			// Intersection time ti

// Check if a point lies on a line segment
bool IsPointOnLine(const Vector2D& point, const Line& line);


#endif// __COLLISION__
