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

// Access system services
#include "../system_services.hpp"

//===================//
//  DECLARATIONS
//===================//

class AABB {

public:

	// Default constructor
	AABB() : bottomLeft_(0, 0), topRight_(0, 0) {}

	// Constructor with min and max points
	AABB(const Vector2D& minPoint, const Vector2D& maxPoint) : bottomLeft_(minPoint), topRight_(maxPoint) {}

	// Copy constructor
	AABB(const AABB& other) : bottomLeft_(other.bottomLeft_), topRight_(other.topRight_) {}

	// Destructor
	~AABB() = default;

	// Getter
	const Vector2D& GetMin() const { return bottomLeft_; }
	const Vector2D& GetMax() const { return topRight_; }

	// Setter
	void SetMin(const Vector2D& minPoint) { bottomLeft_ = minPoint; }
	void SetMax(const Vector2D& maxPoint) { topRight_ = maxPoint; }

	// Method to calculate the width of the Axis Align Bounding Box
	float GetWidth() const { return topRight_.x - bottomLeft_.x; }

	// Method to calculate the height of the Axis Align Bounding Box
	float GetHeight() const { return topRight_.y - bottomLeft_.y; }

private:

	Vector2D bottomLeft_;
	Vector2D topRight_;

};

class Circle {

public:

	// default constructor
	Circle() : center_(0, 0), radius_(0) {}

	// constructor
	Circle(const Vector2D& center, float radius) : center_(center), radius_(radius) {}

	// Getters
	const Vector2D& GetCenter() const { return center_; }
	float GetRadius() const { return radius_; }

	// Setters
	void SetCenter(const Vector2D& center) { center_ = center; }
	void SetRadius(float radius) { radius_ = radius; }

private:

	Vector2D center_;
	float radius_;

};

// Check if there is a collision intersection between rectangle A and rectangle B
bool CheckAABBCollision(const AABB& aabb1,
						const Vector2D& vel1,
						const AABB& aabb2,
						const Vector2D& vel2,
						float& firstTimeOfCollision);

// Check if a point is within Axis Align Bounding Box
bool IsPointWithinAABB(const Vector2D& point, const Vector2D& bottomLeft_, const Vector2D& topRight_);

// Check if there is a collision intersection between circle A and circle B
bool CheckCircleCollision(const Circle& circle1,
						  const Vector2D& vel1,
						  const Circle& circle2,
						  const Vector2D& vel2,
						  float& firstTimeOfCollision);

bool CheckCircleAABBCollision(const Circle& circle,
	                          const Vector2D& circleVel,
	                          const AABB& aabb,
							  const Vector2D& aabbVel,
							  float& firstTimeOfCollision);

Vector2D GetClosestPointOnAABB(const Vector2D& point, const AABB& aabb);

#endif// __COLLISION__
