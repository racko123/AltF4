/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       vector2d.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for 2d vector calculations.
\log        08/09/24 - Created file
\			22/09/24 - Modified from class to struct
*/
//========================================================================================//

// Header Guard
#ifndef __VECTOR2D__ 
#define __VECTOR2D__

//===================//
//  HEADERS
//===================//

// Include math library
#include <cmath>

// Include string output library
#include <iostream>

//===================//
//  DECLARATIONS
//===================//

//The Vector2D class represents a 2D vector.
struct Vector2D
{
	//constructors

	//default constructor
	Vector2D() : x(0.0f), y(0.0f) {}

	//parameterised constructor
	Vector2D(float inputX, float inputY);

	//copy assignment operator
	Vector2D& operator=(const Vector2D& rhs) = default;

	//copy constructor
	Vector2D(const Vector2D& rhs) = default;

	//assignment operators

	//compound addition assignment
	Vector2D& operator+= (const Vector2D& other);

	//compound subtraction assignment
	Vector2D& operator-= (const Vector2D& other);

	//compound scalar multiplication assignment
	Vector2D& operator*= (float scalar);

	//compound scalar division assignment
	Vector2D& operator/= (float scalar);

	//unary negation
	Vector2D operator-() const;

	void SetZero();										//set zero values
	bool IsZero();										//check values is 0
	void Set(float xVal, float yVal);					//set values

	float x;	//the x-coordinate of a vector
	float y;	//the y-coordinate of a vector
};

//binary operators
Vector2D operator+ (const Vector2D& lhs, const Vector2D& rhs);	//addition operator
Vector2D operator- (const Vector2D& lhs, const Vector2D& rhs);	//subtraction operator
Vector2D operator* (const Vector2D& lhs, float rhs);			//scalar multiplication
Vector2D operator* (float lhs, const Vector2D& rhs);			//scalar multiplication
Vector2D operator/ (const Vector2D& lhs, float rhs);			//scalar division

//This function prints the vector2D objects.
std::ostream& operator<<(std::ostream& outputStream, const Vector2D& vector);

//This function takes in the inputVector and normalizes it.
void NormalizeVector(const Vector2D& inputVector, Vector2D& resultVector);

//This function takes in the inputVector and normalizes it, returning the resulting vector.
Vector2D NormalizeVector(const Vector2D& inputVector);

//Takes in the inputVector and returns its length.
float ComputeLength(const Vector2D& inputVector);

//This function takes in the inputVector and returns its squared length.
float ComputeSquareLength(const Vector2D& inputVector);

//This function takes in two 2D vectors and returns the distance between them.
float ComputeDistance(const Vector2D& inputVector1, const Vector2D& inputVector2);

//This function computes the square distance between two 2D vectors.
float ComputeSquareDistance(const Vector2D& inputVector1, const Vector2D& inputVector2);

//This function computes the square distance of a 2D vector.
float ComputeSquareDistance(const Vector2D& inputVector);

//This function computes the dot product of two 2D vectors.
float ComputeDotProduct(const Vector2D& inputVector1, const Vector2D& inputVector2);

//This function computes the magnitude of the cross product of two 2D vectors.
float ComputeCrossProductMagnitude(const Vector2D& inputVector1, const Vector2D& inputVector2);

#endif// __VECTOR2D__