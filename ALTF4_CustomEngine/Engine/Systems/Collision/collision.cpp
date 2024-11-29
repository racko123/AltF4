/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       collision.cpp
\author     Hermione See (h.see@digipen.edu) | 50%
\co-author	Ang Zi Hui (a.zihui@digipen.edu) | 50%
\brief      This file contains the implementation of collision detection between 2D objects
			such as Axis-Aligned Bounding Boxes (AABBs), line segments, and circles.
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

#define EPSILON 1e-6

// ---------- Line ----------

void SetLineSegment(LineSegment& line,					// Line segment reference
					const Vector2D& startPoint,			// Start point of the line segment
					const Vector2D& endPoint)			// End point of the line segment
{
	ComputeNormal(startPoint, endPoint, line.normal);	// Calculate normal (perpendicular to the line) y, -x
	NormalizeVector(line.normal, line.normal);			// Normalise the normal and store in line.normal

	// Assign the start and end points to the line segment
	line.start = startPoint;
	line.end = endPoint;
}

// Check if a point lies on a line segment
bool IsPointOnLine(const Vector2D& point, const LineSegment& line)
{
	Vector2D lineStartToEnd = line.end - line.start;	// Vector representing the line segment (from start to end)
	Vector2D lineStartToPoint = point - line.start;		// Vector from the line's start point to the point

	float crossProductResult = ComputeCrossProductMagnitude(lineStartToEnd, lineStartToPoint);
	if (std::fabs(crossProductResult) != 0) { return false; }	//result != 0 means the point is NOT collinear with the line

	// Check if the point's x-coordinate lies within the bounds of the line segment
	if (point.x < std::min(line.start.x, line.end.x) || point.x > std::max(line.start.x, line.end.x))
	{ return false; }

	// Check if the point's y-coordinate lies within the bounds of the line segment
	if (point.y < std::min(line.start.y, line.end.y) || point.y > std::max(line.start.y, line.end.y))
	{ return false; }

	return true;	//the point is on the line segment
}

bool CheckLineIntersection(const Vector2D& start1,				// Start point of the	first line segment
						   const Vector2D& end1,				// End point of the		first line segment
						   const Vector2D& start2,				// Start point of the	second line segment
						   const Vector2D& end2,				// End point of the		second line segment
						   Vector2D& intersectionPoint,			// Intersection point
						   float& intersectionTime)				// Intersection time
{

	// Helper lambda. Calculates the orientation of three points in a 2D plane.
	// if val == 0 (or more accurately, if fabs(val)<EPSILON), the points all lie on the same line. returns 0
	// if val > 0, the orientation of the three points forms a clockwise turn					 returns 1
	// if val < 0, the orientation of the three points forms a anti-clockwise turn.				 returns 2
	auto ComputeOrientation = [](Vector2D point1, Vector2D point2, Vector2D point3)
		{
			float orientationValue = (point2.y - point1.y) * (point3.x - point2.x) -
										(point2.x - point1.x) * (point3.y - point2.y);

			if (std::fabs(orientationValue) < EPSILON) { return 0; }	// Collinear
			else if (orientationValue > 0) { return 1; }				// Clockwise
			else { return 2; }											// Anti-clockwise
		};

	// Four combinations of orientations
	int orientation1 = ComputeOrientation(start1, end1, start2);		// point start2	relative to line1
	int orientation2 = ComputeOrientation(start1, end1, end2);			// point end2	relative to line1
	int orientation3 = ComputeOrientation(start2, end2, start1);		// point start1	relative to line2
	int orientation4 = ComputeOrientation(start2, end2, end1);			// point end1	relative to line2

	// Checking general case for intersection
	if (orientation1 != orientation2 && orientation3 != orientation4)
	{
		float denominator = (end1.x - start1.x) * (end2.y - start2.y) - (end1.y - start1.y) * (end2.x - start2.x);
		if (std::fabs(denominator) < EPSILON) { return false; }

		intersectionTime = ((start2.x - start1.x) * (end2.y - start2.y) - (start2.y - start1.y) * (end2.x - start2.x)) / denominator;

		// Calculate the intersection point using the parametric equation for line 1
		intersectionPoint.x = start1.x + intersectionTime * (end1.x - start1.x);
		intersectionPoint.y = start1.y + intersectionTime * (end1.y - start1.y);

		return true;
	}

	// Checking special case: lines are collinear
	LineSegment line1 = LineSegment(start1, end1);
	LineSegment line2 = LineSegment(start2, end2);

	// Check if any of the points from line2 are on line1
	if (orientation1 == 0 && IsPointOnLine(start2, line1))	{ return true; }	// point start2 is on line1
	if (orientation2 == 0 && IsPointOnLine(end2, line1))	{ return true; }	// point end2	is on line1

	// Check if any of the points from line1 are on line2
	if (orientation3 == 0 && IsPointOnLine(start1, line2))	{ return true; }	// point start1 is on line2
	if (orientation4 == 0 && IsPointOnLine(end1, line2))	{ return true; }	// point end1	is on line2

	//if lines are collinear and overlapping
	if (orientation1 == 0)
	{
		if (std::max(start2.x, end2.x) >= std::min(line1.start.x, line1.end.x) &&
			std::min(start2.x, end2.x) <= std::max(line1.start.x, line1.end.x) &&
			std::max(start2.y, end2.y) >= std::min(line1.start.y, line1.end.y) &&
			std::min(start2.y, end2.y) <= std::max(line1.start.y, line1.end.y))
		{ return true; }
	}

	return false;
}

// ---------- Axis Align Bounding Box (AABB) ----------

// Check if there is a collision intersection between two Axis Align Bounding Box (AABB) objects
bool CheckAABBCollision(const AABB& aabb1,				// Axis Align Bounding Box 1
						const Vector2D& vel1,			// Velocity of AABB 1
						const AABB& aabb2,				// Axis Aligh Bounding Box 2
						const Vector2D& vel2,			// Velocity of AABB 2
						float& firstTimeOfCollision)	// First time of collision
{
	// Initialize AABB corners
	Vector2D bottomLeftA = aabb1.min;	// Bottom-left corner of the first AABB
	Vector2D topRightA   = aabb1.max;	// Top-right corner of the first AABB
	Vector2D bottomLeftB = aabb2.min;	// Bottom-left corner of the second AABB
	Vector2D topRightB   = aabb2.max;	// Top-right corner of the second AABB

	// Check for immediate overlap
	if (((topRightA.x > bottomLeftB.x) && (bottomLeftA.x < topRightB.x)) &&
		((topRightA.y > bottomLeftB.y) && (bottomLeftA.y < topRightB.y)))
	{ 
		firstTimeOfCollision = 0.f;
		return true;
	}

	float lastTimeOfCollision = DELTA_TIME_EXPLICIT;

	// ---------- for x-axis ----------

	float relativeVelocity = vel2.x - vel1.x;

	if (relativeVelocity < 0) 
	{

		// Case 1: No Overlap and Moving Apart
		if (bottomLeftA.x > topRightB.x) { return false; }

		// Case 4.1
		// The right edge of aabb1 will eventually collide with the left edge of aabb2
		if (topRightA.x < bottomLeftB.x)
		{
			float temp = (topRightA.x - bottomLeftB.x) / relativeVelocity;
			firstTimeOfCollision = temp > firstTimeOfCollision ? temp : firstTimeOfCollision;
		}

		// Case 4.2
		// The left edge of aabb1 will eventually collide with the right edge of aabb2
		if (bottomLeftA.x < topRightB.x)
		{
			float temp = (bottomLeftA.x - topRightB.x) / relativeVelocity;
			lastTimeOfCollision = temp < lastTimeOfCollision ? temp : lastTimeOfCollision;
		}

	}
	else if (relativeVelocity > 0) 
	{
		// Case 2.1: First Collision
		// The left edge of aabb1 will eventually collide with the right edge of aabb2
		if (bottomLeftA.x > topRightB.x)
		{
			float temp = (bottomLeftA.x - topRightB.x) / relativeVelocity;
			firstTimeOfCollision = temp > firstTimeOfCollision ? temp : firstTimeOfCollision;
		}

		// Case 2.2: Last Collision
		// The right edge of aabb1 will eventually collide with the left edge of aabb2
		if (topRightA.x > bottomLeftB.x)
		{
			float temp = (topRightA.x - bottomLeftB.x) / relativeVelocity;
			lastTimeOfCollision = temp < lastTimeOfCollision ? temp : lastTimeOfCollision;
		}

		// Case 3: No Collision and Moving Toward Each Other
		if (topRightA.x < bottomLeftB.x)
		{ return false; }

	}

	// Case 5: No Relative Motion
	else 
	{
		if (topRightA.x < bottomLeftB.x) { return false; }
		else if (bottomLeftA.x > topRightB.x) { return false; }
	}

	// Case 6: Invalid Collision Interval
	// The calculated time intervals for collisions along the x-axis (or y-axis) do not overlap,
	// meaning there is no valid period where both AABBs collide
	if (firstTimeOfCollision > lastTimeOfCollision) { return false; }

	// ---------- for y-axis ----------
	relativeVelocity = vel2.y - vel1.y;

	if (relativeVelocity < 0)
	{

		// Case 1
		if (bottomLeftA.y > topRightB.y) { return false; }

		// Case 4.1: First Collision
		// The top edge of aabb1 is below the bottom edge of aabb2
		if (topRightA.y < bottomLeftB.y)
		{
			float temp = (topRightA.y - bottomLeftB.y) / relativeVelocity;
			firstTimeOfCollision = temp > firstTimeOfCollision ? temp : firstTimeOfCollision;
		}

		// Case 4.2: Last Collision
		if (bottomLeftA.y < topRightB.y)	// The bottom edge of aabb1 is above the top edge of aabb2
		{
			float temp = (bottomLeftA.y - topRightB.y) / relativeVelocity;
			lastTimeOfCollision = temp < lastTimeOfCollision ? temp : lastTimeOfCollision;
		}

	}
	else if (relativeVelocity > 0)
	{

		// Case 2.1: First Collision
		if (bottomLeftA.y > topRightB.y)
		{
			float temp = (bottomLeftA.y - topRightB.y) / relativeVelocity;
			firstTimeOfCollision = temp > firstTimeOfCollision ? temp : firstTimeOfCollision;
		}

		// Case 2.2: Last Collision
		if (topRightA.y > bottomLeftB.y)
		{
			float temp = (topRightA.y - bottomLeftB.y) / relativeVelocity;
			lastTimeOfCollision = temp < lastTimeOfCollision ? temp : lastTimeOfCollision;
		}

		// Case 3: No Collision
		if (topRightA.y < bottomLeftB.y) { return false; }

	}

	// Case 5: No Relative Motion
	else
	{
		// If the objects do not initially overlap, then return false because they definitely cannot collide since nothing is moving
		if (topRightA.y < bottomLeftB.y) { return false; }
		else if (bottomLeftA.y > topRightB.y) { return false; }
	}

	// Case 6: Invalid Collision Interval
	if (firstTimeOfCollision > lastTimeOfCollision) { return false; }
	
	// If it passed every case, return true
	return true;
}

// Check if a point is within the Axis Align Bounding Box (AABB)
bool IsPointWithinAABB(const Vector2D& point, const Vector2D& bottomLeft, const Vector2D& topRight)
{
	return point.x >= bottomLeft.x && point.x <= topRight.x &&
		   point.y >= bottomLeft.y && point.y <= topRight.y;
}

// Get the closest point on Axis Align Bounding Box (AABB) to the given point.
Vector2D GetClosestPointOnAABB(const Vector2D& point, const AABB& aabb)
{
	Vector2D closestPoint;
	closestPoint.x = std::max(aabb.min.x, std::min(point.x, aabb.max.x));
	closestPoint.y = std::max(aabb.min.y, std::min(point.y, aabb.max.y));
	return closestPoint;
}

// Check if a line segment intersects with the Axis Align Bounding Box (AABB)
bool CheckCollisionAABBLine(const AABB& aabb,				// Axis Align Bounding Box
							const Vector2D& aabbVelocity,	// velocity of AABB
							const LineSegment& line,		// Line segment
							Vector2D& intersectionPoint,	// Intersection point
							Vector2D& normalAtCollision,	// Normal vector at collision
							float& intersectionTime,		// Intersection time
							bool checkLineEdges)			// Check collision with line edges
{
	// Compute velocity vector (^V)
	Vector2D V = aabbVelocity;
	Vector2D Vn;
	NormalizeVector(Vn, V);

	// Compute perpendicular vector to velocity (^M)
	Vector2D M{ V.y, -V.x };
	Vector2D Mn;
	NormalizeVector(Mn, M);

	// Compute center of AABB
	Vector2D aabbCenter = (aabb.max + aabb.min) / 2.0f;

	// Compute half extents of AABB
	Vector2D halfExtents = (aabb.max - aabb.min) / 2.0f;

	// Compute AABB extents projections onto the axis
	float extentProjection = abs(ComputeDotProduct(line.normal, Vector2D(halfExtents.x, 0))) +
							 abs(ComputeDotProduct(line.normal, Vector2D(0, halfExtents.y)));

	// Compute distance of AABB center from line
	float Bs = ComputeDotProduct(line.normal, aabbCenter);
	float P0 = ComputeDotProduct(line.normal, line.start);

	float BsP0 = Bs - P0;
	//float P0Bs = P0 - Bs;

	// Check if AABB is starting from inside the offset lines
	if (BsP0 <= -extentProjection)
	{
		// Compute offset line points (simulating LNS1)
		Vector2D startPrime = line.start - extentProjection * line.normal;
		Vector2D endPrime   = line.end - extentProjection * line.normal;

		// Check if the velocity vector ~V is within the end points of LNS1
		if (ComputeDotProduct(M, startPrime - aabbCenter) *
			ComputeDotProduct(M, endPrime - aabbCenter) < 0.f)
		{

			// Compute intersection time
			intersectionTime = (P0 + extentProjection - Bs) / ComputeDotProduct(line.normal, V);

			// Check if intersection time is within valid range
			if (0.f <= intersectionTime && intersectionTime <= 1.f)
			{
				intersectionPoint = aabbCenter + V * intersectionTime;
				normalAtCollision = -line.normal;

				return true; // Intersection
			}

		}
		else
		{

			return CheckMovingAABBToLineEdge(checkLineEdges = false, aabb,
							aabbCenter + aabbVelocity, line,
							intersectionPoint, normalAtCollision, intersectionTime);

		}

	}
	// Check if AABB is starting from outside the offset lines
	else if (BsP0 >= extentProjection)
	{
		// Compute offset line points (simulating LNS1)
		Vector2D startPrime = line.start - extentProjection * line.normal;
		Vector2D endPrime   = line.end - extentProjection * line.normal;

		// Check if the velocity vector ~V is within the end points of LNS2
		if (ComputeDotProduct(M, startPrime - aabbCenter) *
			ComputeDotProduct(M, endPrime - aabbCenter) < 0.f)
		{

			// Compute intersection time
			intersectionTime = (P0 - extentProjection - Bs) / ComputeDotProduct(line.normal, V);

			// Check if intersection time is within valid range
			if (0.f <= intersectionTime && intersectionTime <= 1.f)
			{
				intersectionPoint = aabbCenter + V * intersectionTime;
				normalAtCollision = line.normal;

				return true; // Intersection
			}

		}
		else
		{

			return CheckMovingAABBToLineEdge(checkLineEdges = false, aabb,
							aabbCenter + aabbVelocity, line,
							intersectionPoint, normalAtCollision, intersectionTime);

		}
		
	}
	// AABB is between offset lines
	else
	{
		return CheckMovingAABBToLineEdge(checkLineEdges = true, aabb,
							aabbCenter + aabbVelocity, line,
							intersectionPoint, normalAtCollision, intersectionTime);
	
	}

	return false;	// No intersection

}

// Check if there is collision between a moving Axis Align Bounding Box (AABB) and a line edge
bool CheckMovingAABBToLineEdge(bool withinBothLines,		// Flag for Axis Align Bounding Box between parallel offset lines
							   const AABB& aabb,			// Axis Align Bounding Box data
							   const Vector2D& aabbEnd,		// End Axis Align Bounding Box position
							   const LineSegment& line,		// Line segment
							   Vector2D& intersectionPoint,	// Intersection point
							   Vector2D& normalAtCollision,	// Normal vector at collision
							   float& intersectionTime)
{

	// Compute center of AABB
	Vector2D aabbCenter = (aabb.max + aabb.min) / 2.0f;

	// Compute line segment vector (P0P1)
	Vector2D P0P1 = line.end - line.start;

	// Compute velocity vector
	Vector2D V = aabbEnd - aabbCenter;
	Vector2D Vn;
	NormalizeVector(Vn, V);

	// Compute perpendicular vector for distance calculations
	Vector2D M{ V.y, -V.x };
	Vector2D Mn;
	NormalizeVector(Mn, M);

	// Compute vectors from AABB center to line endpoints
	Vector2D BsP0 = line.start - aabbCenter;
	Vector2D BsP1 = line.end - aabbCenter;

	// Compute half extents of AABB
	Vector2D halfExtents = (aabb.max - aabb.min) / 2.0f;

	// Compute AABB extents projections onto the axis
	float extentProjection = std::abs(ComputeDotProduct(M, Vector2D(halfExtents.x, 0))) +
							std::abs(ComputeDotProduct(M, Vector2D(0, halfExtents.y)));

	if (withinBothLines)
	{
		// P0 side
		if (ComputeDotProduct(BsP0, P0P1) > 0)
		{
			// calculate m = BsP0.^V
			float m = ComputeDotProduct(BsP0, Vn);

			// If AABB movement is facing P0 side (start)
			if (m > 0)
			{
				// Same as P0.^M - Bs.^M (Shortest distance from P0 (start) to ~V)
				float distStart = ComputeDotProduct(BsP0, Mn);

				// Check if AABB movement is going towards P0 (start)
				if (std::abs(distStart) > extentProjection) return 0;	// no collision

				// The next line assumes the circle at collision time with P0
				// Compute s = sqrt(R*R - dist0*dist0)
				float s = std::sqrtf(extentProjection * extentProjection - distStart * distStart);

				// float ti = (m – s) / V.Length();
				intersectionTime = (m - s) / ComputeLength(V);

				// if (ti <= 1)
				if (intersectionTime <= 1)
				{

					// Bi = Bs + ~V * ti
					intersectionPoint = aabbCenter + V * intersectionTime;

					// Normal of reflection is P0Bi normalized
					normalAtCollision = intersectionPoint - line.start;
					NormalizeVector(normalAtCollision, normalAtCollision);

					return true;

				}

			}

		}
		// (BsP1.P0P1 < 0), P1 side
		else
		{
			// calculate m = BsP0.^V
			float m = ComputeDotProduct(BsP1, Vn);

			// If AABB movement is facing P0 side (start)
			if (m > 0)
			{
				// Same as P0.^M - Bs.^M (Shortest distance from P0 (start) to ~V)
				float distEnd = ComputeDotProduct(BsP1, Mn);

				// Check if AABB movement is going towards P0 (start)
				if (std::abs(distEnd) > extentProjection) return 0;	// no collision

				// The next line assumes the circle at collision time with P0
				// Compute s = sqrt(R*R - dist1*dist1)
				float s = std::sqrtf(extentProjection * extentProjection - distEnd * distEnd);

				// float ti = (m – s) / V.Length();
				intersectionTime = (m - s) / ComputeLength(V);

				// if (ti <= 1)
				if (intersectionTime <= 1)
				{

					// Bi = Bs + ~V * ti
					intersectionPoint = aabbCenter + V * intersectionTime;

					// Normal of reflection is P0Bi normalized
					normalAtCollision = intersectionPoint - line.end;
					NormalizeVector(normalAtCollision, normalAtCollision);

					return true;

				}

			}
		}
	}

	return false;	// no collision

}


// ---------- Circle ----------

// Check if there is a collision intersection between two circles
bool CheckCircleCollision(const Circle& circle1,				// Circle 1
						  const Vector2D& velocity1,			// Velocity of Circle 1
						  const Circle& circle2,				// Circle 2
						  const Vector2D& velocity2,			// Velocity of Circle 2
						  float& firstTimeOfCollision)			// First time of collision
{
	Vector2D relativeVelocity = velocity1 - velocity2;
	Vector2D circleAToB = circle2.center - circle1.center;

	// Check for immediate overlap
	float combinedCircleRadius = circle1.radius + circle2.radius;
	float distanceBetweenCircles = ComputeLength(circleAToB);
	if (distanceBetweenCircles < combinedCircleRadius) { return true; }

	// Check if circle1 is behind circle2 in the direction of their relative velocity
	float relativeVelocityMagnitude = ComputeLength(relativeVelocity);

	if (relativeVelocityMagnitude == 0.f) { return false; } // not moving toward each other, will not collide

	Vector2D normalizedRelativeVelocity = NormalizeVector(relativeVelocity);

	float m = ComputeDotProduct(circleAToB, normalizedRelativeVelocity);

	// Check if the circles are too far apart or moving away from each other
	float squaredDistance = ComputeSquareDistance(circleAToB);
	float squaredCombinedRadius = combinedCircleRadius * combinedCircleRadius;

	float dist0 = squaredDistance - m * m;

	if (dist0 >= squaredCombinedRadius) { return false; } //reject

	float squaredCollisionOffset = squaredCombinedRadius - dist0;
	//float adjustedDistance = std::sqrt(dist0);
	float collisionOffset = std::sqrt(squaredCollisionOffset);
	firstTimeOfCollision = (m - collisionOffset) / relativeVelocityMagnitude;

	if (0.f < firstTimeOfCollision && firstTimeOfCollision < 1.f) { return true; }
	else { return false; }
}

// Check if a point is within a circle
bool IsPointWithinCircle(const Vector2D& point, const Circle& circle)
{
	float squaredDistance = ComputeSquareDistance(point, circle.center);
	if (squaredDistance > circle.radius * circle.radius) { return false; }
	return true;	// the point is either inside the circle or on the edge of it
}

// Get the closest point on the circle to the given point.
Vector2D GetClosestPointOnCircle(const Vector2D& point, const Circle& circle)
{
	// Compare distance between point and centre of circle vs radius of circle
	Vector2D circleToPoint = point - circle.center;
	float distance = ComputeLength(circleToPoint);
	// If the point is inside or on the circle, return the point itself
	if (distance <= circle.radius) { return point; }

	// Otherwise, find the closest point by projecting the unit vector outward to the circle's perimeter
	Vector2D normalisedDirection = NormalizeVector(circleToPoint);
	Vector2D closestPoint = circle.center + normalisedDirection * circle.radius;
	return closestPoint;
}

// Check if a circle collides with an Axis Align Bounding Box (AABB)
bool CheckCollisionAABBCircle(const AABB& aabb,					// Axis Align Bounding Box
							  const Vector2D& aabbVelocity,		// Velocity of AABB
							  const Circle& circle,				// Circle
							  const Vector2D& circleVelocity,	// Velocity of Circle
							  Vector2D& intersectionPoint,		// Intersection point
							  Vector2D& normalAtCollision,		// Normal vector at collision
							  float& intersectionTime)			// Intersection time
{
	Vector2D relativeVelocity = aabbVelocity - circleVelocity;

	// Check if the circle is already intersecting the AABB
	Vector2D closestPoint = GetClosestPointOnAABB(circle.center, aabb);
	Vector2D circleToClosestPoint = closestPoint - circle.center;
	// Do the comparison using squared values so don't need to touch square root (and thus preserve accuracy)
	float squaredDistance = ComputeSquareDistance(closestPoint);
	float squaredRadius = circle.radius * circle.radius;
	if (squaredDistance < squaredRadius)
	{
		intersectionPoint = closestPoint;
		normalAtCollision = ComputeNormal(circleToClosestPoint);
		intersectionTime = 0.f;	// collision happens immediately
		return true;			// have collision!
	}

	// Check if the circle intersects the expanded AABB
	// Expand the AABB by the radius of the circle
	AABB expandedAABB =
	{
		{aabb.min.x - circle.radius, aabb.min.y - circle.radius},	// New min (bottom left corner)
		{aabb.max.x + circle.radius, aabb.max.y + circle.radius}	// New max (top right corner)
	};

	Vector2D lineStart = circle.center;
	Vector2D lineEnd = lineStart + relativeVelocity;

	if (CheckCollisionAABBLine(expandedAABB, relativeVelocity,
		LineSegment(lineStart, lineEnd),
		intersectionPoint,
		normalAtCollision,
		intersectionTime,
		true))
	{ return true; }	// have collision!
						// don't need to assign anything else because CheckCollisionAABBLine handles the rest
	
	return false;		// no collision
}

// Check if there is an intersection between a circle and a line segment
bool CheckCircleLineIntersection(const Circle& circle,			// Circle
								 const Vector2D& ptEnd,			// End position of the circle's center
								 const LineSegment& line,		// Line segment
								 Vector2D& intersectionPoint,	// Intersection point
								 Vector2D& normalAtCollision,	// Normal vector at collision time
								 float& intersectionTime,		// Intersection time
								 bool checkLineEdges)			// Check collision with line edges
{
	UNREFERENCED_PARAMETER(checkLineEdges);
	Vector2D circleToEnd				 = ptEnd - circle.center;				// Calculate the velocity of the circle
	Vector2D circleToEndNormal			 = ComputeNormal(circleToEnd);			// Calculate the normal of the circle's velocity
	Vector2D circleToEndNormalisedNormal = NormalizeVector(circleToEndNormal);	// Normalize the normal of the circle's velocity

	float circleProjOnNormal	= ComputeDotProduct(line.normal, circle.center);// Projection of the circle center onto the line's normal vector
	float lineStartProjOnNormal = ComputeDotProduct(line.normal, line.start);	// Projection of the starting pt of the line onto the line's normal vector

	float lineDotCircleToEnd	= ComputeDotProduct(line.normal, circleToEnd);

	// Check if the circle is behind the line relative to its radius
	if ((circleProjOnNormal - lineStartProjOnNormal) <= -(circle.radius))
	{
		// Adjust the line's start and end points based on the circle's radius
		Vector2D lineStartAdjusted = line.start - circle.radius * line.normal;									
		Vector2D lineEndAdjusted = line.end - circle.radius * line.normal;

		// Calculate the vectors from the circle's center to the adjusted start and end points of the line
		Vector2D circleToLineStartAdjusted = lineStartAdjusted - circle.center;
		Vector2D circleLineEndAdjusted = lineEndAdjusted - circle.center;

		// Calculate dot product to test if the vectors change signs (means have intersection)
		float dotStartAdjusted = ComputeDotProduct(circleToEndNormalisedNormal, circleToLineStartAdjusted);
		float dotEndAdjusted = ComputeDotProduct(circleToEndNormalisedNormal, circleLineEndAdjusted);

		// Check if the circle intersects with the line segment
		if ((dotStartAdjusted * dotEndAdjusted) < 0)
		{
			intersectionTime = (lineStartProjOnNormal - circleProjOnNormal - circle.radius) / lineDotCircleToEnd;

			// Check if the intersection time is within 0 to 1, means that it's a valid time
			if (0.f <= intersectionTime && intersectionTime <= 1.f)
			{
				intersectionPoint = circle.center + circleToEnd * intersectionTime;
				normalAtCollision = -(line.normal);
				return true;	//have collision!
			}
		}
		else// Otherwise,
		{
			// if no collision is detected, check whether the circle intersects with the edge of the line
			return CheckMovingCircleToLineEdge(false, circle, ptEnd, line, intersectionPoint, normalAtCollision, intersectionTime);
		}
	}
	// Otherwise, check if the circle is in front of the line relative to its radius
	else if ((circleProjOnNormal - lineStartProjOnNormal) >= circle.radius)
	{
		// Adjust the line's start and end points based on the circle's radius
		Vector2D lineStartAdjusted = line.start + circle.radius * line.normal;
		Vector2D lineEndAdjusted = line.end + circle.radius * line.normal;

		// Calculate the vectors from the circle's center to the adjusted start and end points of the line
		Vector2D circleToLineStartAdjusted = lineStartAdjusted - circle.center;
		Vector2D circleLineEndAdjusted = lineEndAdjusted - circle.center;

		// Calculate dot product to test if the vectors change signs (means have intersection)
		float dotStartAdjusted = ComputeDotProduct(circleToEndNormalisedNormal, circleToLineStartAdjusted);
		float dotEndAdjusted = ComputeDotProduct(circleToEndNormalisedNormal, circleLineEndAdjusted);

		// Check if the circle intersects with the line segment
		if ((dotStartAdjusted * dotEndAdjusted) < 0)
		{
			intersectionTime = (lineStartProjOnNormal - circleProjOnNormal + circle.radius) / lineDotCircleToEnd;

			// Check if the intersection time is within 0 to 1, means that it's a valid time
			if (0.f <= intersectionTime && intersectionTime <= 1.f)
			{
				intersectionPoint = circle.center + circleToEnd * intersectionTime;
				normalAtCollision = line.normal;
				return true;	//have collision!
			}
		}
		else// Otherwise,
		{
			// if no collision is detected, check whether the circle intersects with the edge of the line
			return CheckMovingCircleToLineEdge(false, circle, ptEnd, line, intersectionPoint, normalAtCollision, intersectionTime);
		}
	}
	// If no collision is detected, check whether the circle intersects with the edge of the line
	return CheckMovingCircleToLineEdge(true, circle, ptEnd, line, intersectionPoint, normalAtCollision, intersectionTime);
}

// Check if there is an intersection between a circle and a line edge
bool CheckMovingCircleToLineEdge(bool withinBothLines,			// Flag 
								const Circle& circle,			// Circle
								const Vector2D& ptEnd,			// End circle position
								const LineSegment& line,		// Line segment
								Vector2D& intersectionPoint,	// Intersection point
								Vector2D& normalAtCollision,	// Normal vector at collision time
								float& intersectionTime)		// Intersection time
{
	// If the circle is starting from inbetween both imaginary lines,
	if (withinBothLines)
	{
		Vector2D lineStartToEnd = line.end - line.start;
		Vector2D circleToLineStart = line.start - circle.center;	
		Vector2D circleToLineEnd = line.end - circle.center;
		float circleToLineStartDotLineStartToEnd = ComputeDotProduct(circleToLineStart, lineStartToEnd);

		if (circleToLineStartDotLineStartToEnd > 0)
		{
			Vector2D circleToEnd = ptEnd - circle.center;
			Vector2D normalisedCircleToEnd = NormalizeVector(circleToEnd);
			float circleToLineStart_dot_V = ComputeDotProduct(circleToLineStart, normalisedCircleToEnd);
			if (circleToLineStart_dot_V > 0)
			{
				// Reaching here means the circle movement is facing P0
				Vector2D normalisedCircleNormal = ComputeNormal(normalisedCircleToEnd);
				float distanceToStartPoint = ComputeDotProduct(circleToLineStart, normalisedCircleNormal);

				if (std::abs(distanceToStartPoint) > circle.radius) { return 0; }	//If dist0 is larger than radius of circle, return no collision
				
				//Reaching here means the circle movement is going towards P0

				//The next line assumes the circle at collision time with P0
				float collisionOffset = std::sqrt(circle.radius * circle.radius - distanceToStartPoint * distanceToStartPoint);
				intersectionTime = (circleToLineStart_dot_V - collisionOffset) / ComputeLength(circleToEnd);
				if (intersectionTime <= 1)
				{
					intersectionPoint = circle.center + (circleToEnd * intersectionTime);
					NormalizeVector(intersectionPoint - line.start, normalAtCollision);
					return true;
				}
			}
		}
		else
		{
			Vector2D circleToEnd = ptEnd - circle.center;
			Vector2D normalisedCircleStartToEnd;
			NormalizeVector(normalisedCircleStartToEnd, circleToEnd);
			float BsP1_dot_V = ComputeDotProduct(circleToLineEnd, normalisedCircleStartToEnd);

			if (BsP1_dot_V > 0)
			{
				// Reaching here means the circle movement is facing P1
				Vector2D normalisedCircleNormal = NormalizeVector(normalisedCircleStartToEnd);
				float distanceToEndPoint = ComputeDotProduct(circleToLineEnd, normalisedCircleNormal);
				// If dist1 is larger than radius of circle, return no collision
				if (std::abs(distanceToEndPoint) > circle.radius) { return false; }
				
				// Reaching here means the circle movement is going towards P1
				// The next line assumes the circle at collision time with P1
				float collisionOffset = std::sqrt(circle.radius * circle.radius - distanceToEndPoint * distanceToEndPoint);
				intersectionTime = (BsP1_dot_V - collisionOffset) / ComputeLength(circleToEnd);
				if (intersectionTime <= 1)
				{
					intersectionPoint = circle.center + circleToEnd * intersectionTime;
					NormalizeVector(intersectionPoint - line.end, normalAtCollision);
					return true;
				}
			}
		}
	}
	// Otherwise, if the circle is not starting inbetween both imaginary lines,
	else
	{
		//Check which line edge,P0 or P1, is closer to the velocity vector V
		bool lineStartSide = false;

		Vector2D circleCenterToLineStart = line.start - circle.center;	
		Vector2D circleToLineEnd = line.end - circle.center;
		Vector2D circleToEnd = ptEnd - circle.center;

		Vector2D normalisedCircleStartToEnd = NormalizeVector(circleToEnd);
		Vector2D normalisedCircleNormal = ComputeNormal(normalisedCircleStartToEnd);

		float distanceToStartPoint = ComputeDotProduct(circleCenterToLineStart, normalisedCircleNormal);
		float distanceToEndPoint = ComputeDotProduct(circleToLineEnd, normalisedCircleNormal);
		float distanceToStartPointAbsolute = std::abs(distanceToStartPoint);
		float distanceToEndPointAbsolute = std::abs(distanceToEndPoint);

		if (distanceToStartPointAbsolute > circle.radius && distanceToEndPointAbsolute > circle.radius)
		{ return false;	}	//return no collision
		
		else if (distanceToStartPointAbsolute <= circle.radius && distanceToEndPointAbsolute <= circle.radius)
		{
			float m0 = ComputeDotProduct(circleCenterToLineStart, normalisedCircleStartToEnd);
			float m1 = ComputeDotProduct(circleToLineEnd, normalisedCircleStartToEnd);	
			if (std::abs(m0) < std::abs(m1)) { lineStartSide = true; }
			else { lineStartSide = false; }
		}
		else if (distanceToStartPointAbsolute <= circle.radius) { lineStartSide = true; }
		else { lineStartSide = false; }

		if (lineStartSide)
		{
			float circleCenterToLineStart_dot_V = ComputeDotProduct(circleCenterToLineStart, normalisedCircleStartToEnd);

			if (circleCenterToLineStart_dot_V < 0) { return false; }						//return No Collision, moving away
		
			else
			{																	
				//Reaching here means the circle movement is going towards P0
				//The next line assumes the circle at collision time with P0
				float collisionOffset = std::sqrt(circle.radius * circle.radius - distanceToStartPoint * distanceToStartPoint);
				intersectionTime = (circleCenterToLineStart_dot_V - collisionOffset) / ComputeLength(circleToEnd);
				if (intersectionTime <= 1)
				{
					intersectionPoint = circle.center + circleToEnd * intersectionTime;
					NormalizeVector(intersectionPoint - line.start, normalAtCollision);
					return true;
				}
			}
		}
		else
		{	// Else if circle is closer to P0,
			float BsP1_dot_V = ComputeDotProduct(circleToLineEnd, normalisedCircleStartToEnd);
			if (BsP1_dot_V < 0) { return false;	}	//return No Collision, moving away
				
			else
			{
				// Reaching here means the circle movement is going towards P1
				// The next line assumes the circle at collision time with P1
				float collisionOffset = std::sqrt(circle.radius * circle.radius - distanceToEndPoint * distanceToEndPoint);
				intersectionTime = (BsP1_dot_V - collisionOffset) / ComputeLength(circleToEnd);
				if (intersectionTime <= 1)
				{
					intersectionPoint = circle.center + circleToEnd * intersectionTime;
					NormalizeVector(intersectionPoint - line.end, normalAtCollision);
					return true;
				}
			}
		}
	}
	return false;
}


// ---------- Helper Functions ----------

// Calculate the normal based on the given start and end points and store it in the given normalResult vector.
void ComputeNormal(const Vector2D& startInput, const Vector2D& endInput, Vector2D& normalResult)
{
	Vector2D startToEnd = endInput - startInput;				// Calculate the vector from start to end
	normalResult = { startToEnd.y, -startToEnd.x };				// Calculate normal (perpendicular to the line) y, -x
	NormalizeVector(normalResult, normalResult);				// Normalise the normal
}

// Calculate the normal based on the given vectorInput and store it in the given normalResult vector.
void ComputeNormal(const Vector2D& vectorInput, Vector2D& normalResult)
{
	normalResult = { vectorInput.y, -vectorInput.x };			// Calculate normal (perpendicular to the line) y, -x
	NormalizeVector(normalResult, normalResult);				// Normalise the normal and store it in the given normalResult vector
}

// Calculate the normal based on the given vector and return the result.
Vector2D ComputeNormal(const Vector2D& vectorInput)
{
	Vector2D normalResult = { vectorInput.y, -vectorInput.x };	// Calculate normal (perpendicular to the line) y, -x
	NormalizeVector(normalResult, normalResult);				// Normalise the normal
	return normalResult;										// Return the normal vector
}