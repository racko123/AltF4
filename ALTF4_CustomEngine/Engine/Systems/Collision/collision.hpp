/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision.hpp
\author     Hermione See (h.see@digipen.edu)	| 50%
\co-author	Ang Zi Hui (a.zihui@digipen.edu)	| 50%
\brief      This file contains function declarations for collision detection between 2D
			objects such as Axis-Aligned Bounding Boxes (AABBs), line segments, and circles.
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

// For the vector 2D class.
#include "../../../Precompiled/Math/vector2d.hpp"

//===================//
//  DECLARATIONS
//===================//

// ---------- Helper Functions ----------

// Calculate the normal based on the given start and end points and store it in the given normalResult vector.
void ComputeNormal(const Vector2D& startInput, const Vector2D& endInput, Vector2D& normalResult);

// Calculate the normal based on the given vectorInput and store it in the given normalResult vector.
void ComputeNormal(const Vector2D& vectorInput, Vector2D& normalResult);

// Calculate the normal based on the given vector and return the result.
Vector2D ComputeNormal(const Vector2D& vectorInput);

// Struct AABB (Axis-Aligned Bounding Box) represents a 2D Axis-Aligned Bounding Box
struct AABB
{
	public:

		// Default constructor
		AABB() : min(0, 0), max(0, 0), height(0.f), width(0.f) {}

		// Constructor with min and max points
		AABB(const Vector2D& minPointInput, const Vector2D& maxPointInput) : min(minPointInput), max(maxPointInput)
		{
			height = max.y - min.y;
			width = max.x - min.x;
		}

		// Copy constructor
		AABB(const AABB& other) : min(other.min), max(other.max), height(other.height), width(other.width) {}

		// Destructor
		~AABB() = default;

		// Method to calculate the width of the Axis Align Bounding Box
		float GetWidth() const { return max.x - min.x; }

		// Method to calculate the height of the Axis Align Bounding Box
		float GetHeight() const { return max.y - min.y; }

		// Member variables
		Vector2D min;		// Minimum point of Axis Align Bounding Box (bottom left)
		Vector2D max;		// Maximum point of Axis Align Bounding Box (top right)
		float height;		// Height of the Axis Align Bounding Box
		float width;		// Width of the Axis Align Bounding Box
};

// struct LineSegment represents a line segment.
struct LineSegment
{
	public:

		// Default constructor
		LineSegment() : start(0, 0), end(0, 0), normal(0 ,0) {}

		// Constructor with start and end points.
		LineSegment(const Vector2D& startInput, const Vector2D& endInput) : start(startInput), end(endInput)
		{ ComputeNormal(startInput, endInput, this->normal); }

		// Copy constructor
		LineSegment(const LineSegment& other) : start(other.start), end(other.end), normal(other.normal) {}

		// Destructor
		~LineSegment() = default;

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
		Vector2D normal;			// Normal of the line
};

struct Circle
{
	public:

		// Default constructor
		Circle() : center(0, 0), radius(0) {}

		// Constructor with center and radius
		Circle(const Vector2D& centerInput, const float& radiusInput) : center(centerInput), radius(radiusInput) {}

		// Copy constructor
		Circle(const Circle& other) : center(other.center), radius(other.radius) {}

		// Destructor
		~Circle() = default;

		// Member variables
		Vector2D center;
		float radius;
};


// ---------- Line ----------

void SetLineSegment(LineSegment& line,							// Line segment reference
					const Vector2D& startPoint,					// Start point of the line segment
					const Vector2D& endPoint);					// End point of the line segment

// Check if a point lies on a line segment
bool IsPointOnLine(const Vector2D& point, const LineSegment& line);

// Check if two line segments intersect.
bool CheckLineIntersection(const Vector2D& start1,				// Start point of the	first line segment
						   const Vector2D& end1,				// End point of the		first line segment
						   const Vector2D& start2,				// Start point of the	second line segment
						   const Vector2D& end2,				// End point of the		second line segment
						   Vector2D& intersectionPoint,			// Intersection point
						   float& intersectionTime);			// Intersection time


// ---------- Axis Align Bounding Box (AABB) ----------

// Check if there is a collision intersection between two Axis Align Bounding Box (AABB) objects
bool CheckAABBCollision(const AABB& aabb1,						// Axis Align Bounding Box 1
						const Vector2D& vel1,					// Velocity of AABB 1
						const AABB& aabb2,						// Axis Aligh Bounding Box 2
						const Vector2D& vel2,					// Velocity of AABB 2
						float& firstTimeOfCollision);			// First time of collision

// Check if a point is within the Axis Align Bounding Box (AABB)
bool IsPointWithinAABB(const Vector2D& point, const Vector2D& bottomLeft, const Vector2D& topRight);

// Get the closest point on Axis Align Bounding Box (AABB) to the given point.
// If the point is inside the AABB, the closest point is the point itself.
// If the point is outside the AABB, the closest point is the nearest boundary of the AABB.
Vector2D GetClosestPointOnAABB(const Vector2D& point, const AABB& aabb);

// Check if a line segment intersects with the Axis Align Bounding Box (AABB)
bool CheckCollisionAABBLine(const AABB& aabb,					// Axis Align Bounding Box
						    const Vector2D& aabbVelocity,		// Velocity of AABB
						    const LineSegment& line,			// Line segment
						    Vector2D& intersectionPoint,		// Intersection point
						    Vector2D& normalAtCollision,		// Normal vector at collision
						    float& intersectionTime,			// Intersection time ti
						    bool checkLineEdges = true);		// Check collision with line edges

// Check if there is collision between a moving Axis Align Bounding Box (AABB) and a line edge
bool CheckMovingAABBToLineEdge(bool withinBothLines,            // Flag for Axis Align Bounding Box between parallel offset lines
							   const AABB& aabb,                // Axis Align Bounding Box data
							   const Vector2D& aabbEnd,         // End Axis Align Bounding Box position
							   const LineSegment& line,			// Line segment
							   Vector2D& intersectionPoint,     // Intersection point
						   	   Vector2D& normalAtCollision,     // Normal vector at collision
							   float& intersectionTime);		// Intersection time ti


// ---------- Circle ----------

// Check if there is a collision intersection between two circles
bool CheckCircleCollision(const Circle& circle1,				// Circle 1
						  const Vector2D& velocity1,			// Velocity of Circle 1
						  const Circle& circle2,				// Circle 2
						  const Vector2D& velocity2,			// Velocity of Circle 2
						  float& firstTimeOfCollision);			// First time of collision

// Check if a point is within a circle
bool IsPointWithinCircle(const Vector2D& point, const Circle& circle);

// Get the closest point on the circle to the given point.
// If the point is inside the circle, the closest point is the point itself.
// If the point is outside the circle, the closest point is the nearest boundary of the circle.
Vector2D GetClosestPointOnCircle(const Vector2D& point, const Circle& circle);

// Check if a circle collides with an Axis Align Bounding Box (AABB)
bool CheckCollisionAABBCircle(const AABB& aabb,					// Axis Align Bounding Box
							  const Vector2D& aabbVelocity,		// Velocity of AABB
							  const Circle& circle,				// Circle
							  const Vector2D& circleVelocity,	// Velocity of Circle
							  Vector2D& intersectionPoint,		// Intersection point
							  Vector2D& normalAtCollision,		// Normal vector at collision
							  float& intersectionTime);			// Intersection time

// Check if there is an intersection between a circle and a line segment
bool CheckCircleLineIntersection(const Circle& circle,			// Circle
								 const Vector2D& ptEnd,			// End circle position
								 const LineSegment& line,		// Line segment
								 Vector2D& intersectionPoint,	// Intersection point
								 Vector2D& normalAtCollision,	// Normal vector at collision time
								 float& intersectionTime,		// Intersection time
								 bool checkLineEdges = true);	// Check collision with line edges

// Check if there is an intersection between a circle and a line edge
bool CheckMovingCircleToLineEdge(bool withinBothLines,			// Flag 
								 const Circle& circle,			// Circle
								 const Vector2D& ptEnd,			// End circle position
								 const LineSegment& line,		// Line segment
								 Vector2D& intersectionPoint,	// Intersection point
								 Vector2D& normalAtCollision,	// Normal vector at collision time
								 float& intersectionTime);		// Intersection time

#endif// __COLLISION__