/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       vector2d.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for 2d vector calculations.
\log        08/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __VECTOR2D__ 
#define __VECTOR2D__

//===================//
//  HEADERS
//===================//

// Pre-compiled header for standard libraries
#include "../pch.hpp"

//===================//
//  DECLARATIONS
//===================//

namespace Engine
{

	//The Vector2D class represents a 2D vector.
	class Vector2D
	{
	public:
		//constructors
		Vector2D() : x_(0.0f), y_(0.0f) {}					//default constructor
		Vector2D(float inputX, float inputY);				//parameterised constructor

		Vector2D& operator=(const Vector2D& rhs) = default;	//copy assignment operator
		Vector2D(const Vector2D& rhs) = default;			//copy constructor

		//assignment operators
		Vector2D& operator += (const Vector2D& other);		//compound addition assignment
		Vector2D& operator -= (const Vector2D& other);		//compound subtraction assignment
		Vector2D& operator *= (float scalar);				//compound scalar multiplication assignment
		Vector2D& operator /= (float scalar);				//compound scalar division assignment

		Vector2D operator -() const;						//unary negation
		
		//accessors - provide read only access
		float GetX() const { return x_; }
		float GetY() const { return y_; }

		//mutators - allows modifications of data members
		void SetX(float inputX) { x_ = inputX; }
		void SetY(float inputY) { y_ = inputY; }

		//This function converts vector2d to string
		//Example std::cout << myVectorName.toString() << std::endl;
		std::string ToString() const;

	private:
		float x_;	//the x-coordinate of a vector
		float y_;	//the y-coordinate of a vector
	};

	//binary operators
	Vector2D operator + (const Vector2D& lhs, const Vector2D& rhs);	//addition operator
	Vector2D operator - (const Vector2D& lhs, const Vector2D& rhs);	//subtraction operator
	Vector2D operator * (const Vector2D& lhs, float rhs);			//scalar multiplication
	Vector2D operator * (float lhs, const Vector2D& rhs);			//scalar multiplication
	Vector2D operator / (const Vector2D& lhs, float rhs);			//scalar division


	//This function takes in the inputVector and normalizes it, returning the resultVector.
	void NormalizeVector(const Vector2D& inputVector, Vector2D& resultVector);

	// Takes in the inputVector and returns its length.
	float ComputeLength(const Vector2D& inputVector);

	//This function takes in the inputVector and returns its squared length.
	float ComputeSquareLength(const Vector2D& inputVector);

	//This function takes in two 2D vectors and returns the distance between them.
	float ComputeDistance(const Vector2D& inputVector1, const Vector2D& inputVector2);

	//This function computes the square distance between two 2D vectors.
	float ComputeSquareDistance(const Vector2D& inputVector1, const Vector2D& inputVector2);

	//This function computes the dot product of two 2D vectors.
	float ComputeDotProduct(const Vector2D& inputVector1, const Vector2D& inputVector2);

	//This function computes the magnitude of the cross product of two 2D vectors.
	float ComputeCrossProductMagnitude(const Vector2D& inputVector1, const Vector2D& inputVector2);

} //end Math namespace

#endif	__VECTOR2D__