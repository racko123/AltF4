/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       vector2d.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for 2d vector calculations.
\log        08/09/24 - Created file
\			22/09/24 - Modified from class to struct
*/
//========================================================================================//


//===================//
//  HEADERS
//===================//

// Main header
#include "vector2d.hpp"

//===================//
//  DEFINITIONS
//===================//

//member functions
//parameterised constructor
Vector2D::Vector2D(float inputX, float inputY) :
					x_{ inputX }, y_{ inputY } {}

//This function prints the vector2D objects.
std::ostream& operator<<(std::ostream& outputStream, const Vector2D& vector)
{
	outputStream << "(" << vector.x_ << "," << vector.y_ << ")";
	return outputStream;
}

//assignment operators

//compound addition assignment
Vector2D& Vector2D::operator += (const Vector2D& other)
{
	x_ += other.x_;
	y_ += other.y_;
	return *this;	//returns a reference to the current object
}

//compound subtraction assignment
Vector2D& Vector2D::operator -= (const Vector2D& other)
{
	x_ -= other.x_;
	y_ -= other.y_;
	return *this;	//returns a reference to the current object
}

//compound scalar multiplication assignment
Vector2D& Vector2D::operator *= (float scalar)
{
	x_ *= scalar;
	y_ *= scalar;
	return *this;	//returns a reference to the current object
}

//compound scalar division assignment
Vector2D& Vector2D::operator /= (float scalar)
{
	x_ /= scalar;
	y_ /= scalar;
	return *this;	//returns a reference to the current object
}

//unary negation
Vector2D Vector2D::operator -() const
{
	return Vector2D(-x_, -y_);
}

//non-member functions

//binary operations

//addition operator
Vector2D operator + (const Vector2D& lhs, const Vector2D& rhs)
{
	Vector2D resultVector = lhs;
	resultVector += rhs;
	return resultVector;
}

//subtraction operator
Vector2D operator - (const Vector2D& lhs, const Vector2D& rhs)
{
	Vector2D resultVector = lhs;
	resultVector -= rhs;
	return resultVector;
}

//scalar multiplication (float * Vector2D)
Vector2D operator * (const Vector2D& lhs, float rhs)
{
	Vector2D resultVector = lhs;
	resultVector *= rhs;
	return resultVector;
}

//scalar multiplication (Vector2D * float) 
Vector2D operator * (float lhs, const Vector2D& rhs)
{
	Vector2D resultVector = rhs;
	resultVector *= lhs;
	return resultVector;
}

//scalar division
Vector2D operator / (const Vector2D& lhs, float rhs)
{
	if (rhs == 0.0f)										//if the divisor is 0,
	{
		throw "Division by zero is not allowed.";	//throw error
	}
	Vector2D resultVector = lhs;
	resultVector /= rhs;
	return resultVector;
}

//This function takes in the inputVector and normalizes it, returning the resultVector.
void NormalizeVector(const Vector2D& inputVector, Vector2D& resultVector)
{
	resultVector = inputVector / ComputeLength(inputVector);
}

//This function takes in the inputVector and returns its length.
float ComputeLength(const Vector2D& inputVector)
{
	return sqrt(inputVector.x_ * inputVector.x_ + inputVector.y_ * inputVector.y_);
}

//This function takes in the inputVector and returns its squared length.
float ComputeSquareLength(const Vector2D& inputVector)
{
	return inputVector.x_ * inputVector.x_ + inputVector.y_ * inputVector.y_;
}

//This function takes in two 2D vectors and returns the distance between them.
float ComputeDistance(const Vector2D& inputVector1, const Vector2D& inputVector2)
{
	Vector2D resultVector = inputVector1 - inputVector2;
	return ComputeLength(resultVector);
}

//This function computes the square distance between two 2D vectors.
float ComputeSquareDistance(const Vector2D& inputVector1, const Vector2D& inputVector2)
{
	Vector2D resultVector = inputVector1 - inputVector2;
	return ComputeSquareLength(resultVector);
}

//This function computes the dot product of two 2D vectors.
float ComputeDotProduct(const Vector2D& inputVector1, const Vector2D& inputVector2)
{
	return inputVector1.x_ * inputVector2.x_ + inputVector1.y_ * inputVector2.y_;
}

//This function computes the magnitude of the cross product of two 2D vectors.
float ComputeCrossProductMagnitude(const Vector2D& inputVector1, const Vector2D& inputVector2)
{
	return inputVector1.x_ * inputVector2.y_ - inputVector2.x_ * inputVector1.y_;
}