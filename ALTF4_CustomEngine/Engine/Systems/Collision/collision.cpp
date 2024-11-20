/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision.cpp
\author     Hermione See (h.see@digipen.edu)
\brief      This file includes function definitions for collision checks between objects.
\log        13/09/24 - Created file
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "collision.hpp"

// Access system services
#include "../system_services.hpp"

//===================//
//  DEFINITIONS
//===================//

bool CheckAABBCollision(const AABB& aabb1,
						const Vector2D& vel1,
						const AABB& aabb2,
						const Vector2D& vel2,
						float& firstTimeOfCollision) 
{

	Vector2D bottomLeftA_ = aabb1.min;
	Vector2D topRightA_   = aabb1.max;
	Vector2D bottomLeftB_ = aabb2.min;
	Vector2D topRightB_   = aabb2.max;

	if (((topRightA_.x > bottomLeftB_.x) && (bottomLeftA_.x < topRightB_.x)) &&
		((topRightA_.y > bottomLeftB_.y) && (bottomLeftA_.y < topRightB_.y)))
	{ 
		firstTimeOfCollision = 0.0f;
		return true;
	}

	float lastTimeOfCollision_ = DELTA_TIME_EXPLICIT;

	// ---------- for x-axis ----------

	float relVel_ = vel2.x - vel1.x;

	if (relVel_ < 0) 
	{

		// Case 1
		if (bottomLeftA_.x > topRightB_.x) { return false; }

		// Case 4.1
		if (topRightA_.x < bottomLeftB_.x)
		{
			float temp_ = (topRightA_.x - bottomLeftB_.x) / relVel_;
			firstTimeOfCollision = temp_ > firstTimeOfCollision ? temp_ : firstTimeOfCollision;
		}

		// Case 4.2
		if (bottomLeftA_.x < topRightB_.x)
		{
			float temp_ = (bottomLeftA_.x - topRightB_.x) / relVel_;
			lastTimeOfCollision_ = temp_ < lastTimeOfCollision_ ? temp_ : lastTimeOfCollision_;
		}

	}
	else if (relVel_ > 0) 
	{

		// Case 2.1
		if (bottomLeftA_.x > topRightB_.x)
		{
			float temp_ = (bottomLeftA_.x - topRightB_.x) / relVel_;
			firstTimeOfCollision = temp_ > firstTimeOfCollision ? temp_ : firstTimeOfCollision;
		}

		// Case 2.2
		if (topRightA_.x > bottomLeftB_.x)
		{
			float temp_ = (topRightA_.x - bottomLeftB_.x) / relVel_;
			lastTimeOfCollision_ = temp_ < lastTimeOfCollision_ ? temp_ : lastTimeOfCollision_;
		}

		// Case 3
		if (topRightA_.x < bottomLeftB_.x)
		{
			return false;
		}

	}

	// Case 5
	else 
	{
		if (topRightA_.x < bottomLeftB_.x) 
		{
			return false;
		}
		else if (bottomLeftA_.x > topRightB_.x)
		{
			return false;
		}
	}

	// Case 6
	if (firstTimeOfCollision > lastTimeOfCollision_) { return false; }

	// ---------- for y-axis ----------
	relVel_ = vel2.y - vel1.y;

	if (relVel_ < 0)
	{

		// Case 1
		if (bottomLeftA_.y > topRightB_.y) { return false; }

		// Case 4.1
		if (topRightA_.y < bottomLeftB_.y)
		{
			float temp_ = (topRightA_.y - bottomLeftB_.y) / relVel_;
			firstTimeOfCollision = temp_ > firstTimeOfCollision ? temp_ : firstTimeOfCollision;
		}

		// Case 4.2
		if (bottomLeftA_.y < topRightB_.y)
		{
			float temp_ = (bottomLeftA_.y - topRightB_.y) / relVel_;
			lastTimeOfCollision_ = temp_ < lastTimeOfCollision_ ? temp_ : lastTimeOfCollision_;
		}

	}
	else if (relVel_ > 0)
	{

		// Case 2.1
		if (bottomLeftA_.y > topRightB_.y)
		{
			float temp_ = (bottomLeftA_.y - topRightB_.y) / relVel_;
			firstTimeOfCollision = temp_ > firstTimeOfCollision ? temp_ : firstTimeOfCollision;
		}

		// Case 2.2
		if (topRightA_.y > bottomLeftB_.y)
		{
			float temp_ = (topRightA_.y - bottomLeftB_.y) / relVel_;
			lastTimeOfCollision_ = temp_ < lastTimeOfCollision_ ? temp_ : lastTimeOfCollision_;
		}

		// Case 3
		if (topRightA_.y < bottomLeftB_.y)
		{
			return false;
		}

	}

	// Case 5
	else
	{
		if (topRightA_.y < bottomLeftB_.y)
		{
			return false;
		}
		else if (bottomLeftA_.y > topRightB_.y)
		{
			return false;
		}
	}

	// Case 6
	if (firstTimeOfCollision > lastTimeOfCollision_) { return false; }

	return true;
}

bool IsPointWithinAABB(const Vector2D& point, const Vector2D& bottomLeft_, const Vector2D& topRight_)
{
	return point.x >= bottomLeft_.x && point.x <= topRight_.x &&
		   point.y >= bottomLeft_.y && point.y <= topRight_.y;
}

Vector2D GetClosestPointOnAABB(const Vector2D& point, const AABB& aabb)
{
	Vector2D closestPoint;
	closestPoint.x = std::max(aabb.min.x, std::min(point.x, aabb.max.x));
	closestPoint.y = std::max(aabb.min.y, std::min(point.y, aabb.max.y));
	return closestPoint;
}


