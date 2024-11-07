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

//===================//
//  DECLARATIONS
//===================//

class AABB {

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

/*class ConvexPolygon
{
public:

	// Get transformed vertices based on position, rotation, and scale
	void UpdateWorldVertices(const Vector2D& position, float rotation, const Vector2D& scale) {
		worldVertices.resize(vertices.size());
		for (size_t i = 0; i < vertices.size(); ++i) {
			// First scale
			Vector2D scaled = vertices[i] * (scale.x, scale.y);

			// Then rotate - vertices are in local space relative to object center
			float cos_r = std::cos(rotation);
			float sin_r = std::sin(rotation);

			Vector2D rotated
			(
				scaled.x * cos_r - scaled.y * sin_r,
				scaled.x * sin_r + scaled.y * cos_r
			);

			// Finally translate to world position
			worldVertices[i] = rotated + position;
		}
	}

	// Get all edges of polygon
	std::vector<Vector2D> GetEdges() const
	{
		std::vector<Vector2D> edges;

		for (size_t i = 0; i < worldVertices.size(); ++i)
		{
			Vector2D edge = worldVertices[(i + 1) % worldVertices.size()] - worldVertices[i];
			edges.push_back(edge);
		}
		return edges;
	}

	std::vector<Vector2D> vertices;				// Vertices in local space
	std::vector<Vector2D> worldVertices;		// Vertices in world space
};*/

/*class Circle {

public:

	// default constructor
	Circle() : center_(0, 0), radius_(0) {}

	// constructor
	Circle(const Vector2D& center, float radius) : center_(center), radius_(radius) {}

	// get center position of circle collision
	const Vector2D& GetCenter() const { return center_; }

	// get radius of circle collision
	float GetRadius() const { return radius_; }

	// Set center position of circle collision
	void SetCenter(const Vector2D& center) { center_ = center; }

	// set radius of circle collision
	void SetRadius(float radius) { radius_ = radius; }

private:

	Vector2D center_;			// position of circle collision
	float radius_;				// radius of circle collision

};*/

// Check if there is a collision intersection between rectangle A and rectangle B
bool CheckAABBCollision(const AABB& aabb1,							// Axis Align Bounding Box 1
						const Vector2D& vel1,						// velocity of AABB 1
						const AABB& aabb2,							// Axis Aligh Bounding Box 2
						const Vector2D& vel2,						// velocity of AABB 2
						float& firstTimeOfCollision);				// first time of collision

// Check if a point is within Axis Align Bounding Box
bool IsPointWithinAABB(const Vector2D& point, const Vector2D& bottomLeft_, const Vector2D& topRight_);

// Check if there is a collision intersection between circle A and circle B
//bool CheckCircleCollision(const Circle& circle1,
//						  const Vector2D& vel1,
//						  const Circle& circle2,
//						  const Vector2D& vel2,
//						  float& firstTimeOfCollision);

// Check if there is a collision intersection between reactangle and circle
//bool CheckCircleAABBCollision(const Circle& circle,
//	                          const Vector2D& circleVel,
//	                          const AABB& aabb,
//							  const Vector2D& aabbVel,
//							  float& firstTimeOfCollision);

// Get closest point on Axis Align Bounding Box
Vector2D GetClosestPointOnAABB(const Vector2D& point, const AABB& aabb);

#endif// __COLLISION__
