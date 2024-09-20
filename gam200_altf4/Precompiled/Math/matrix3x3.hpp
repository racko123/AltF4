/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       matrix3x3.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function declarations for 3x3 matrix calculations.
\log        12/09/24 - Created file
*/
//========================================================================================//

// Header Guard
#ifndef __MATRIX__ 
#define __MATRIX__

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
	class Matrix3x3
	{
	public:
		Matrix3x3();											//default constructor
		Matrix3x3(float m00, float m01, float m02,				//parameterised constructor
				  float m10, float m11, float m12,
				  float m20, float m21, float m22);

		Matrix3x3& operator=(const Matrix3x3& rhs) = default;	//copy assignment operator
		Matrix3x3(const Matrix3x3& rhs) = default;				//copy constructor

		//assignment operators
		Matrix3x3& operator += (const Matrix3x3& other);		//compound addition assignment
		Matrix3x3& operator -= (const Matrix3x3& other);		//compound subtraction assignment
		//Matrix3x3& operator *= (const Matrix3x3& other);		//compound matrix multiplication assignment
		Matrix3x3& operator *= (float scalar);					//compound scalar multiplication assignment

		Matrix3x3 operator -() const;							//unary negation

		//accessors - provide read only access
		float GetMatrix(unsigned int row, unsigned int column) const
		{
			return matrix[row][column];
		}

		void SetMatrix(unsigned int row, unsigned int column, float value)
		{
			matrix[row][column] = value;
		}

		//std::string ToString() const;

	private:
		/*2d array to represent 3x3 matrix
		read as matrix[row, left to right][column, up to down]*/
		float matrix[3][3];
	};

	//binary operators
	Matrix3x3 operator + (const Matrix3x3& lhs, const Matrix3x3& rhs);	//addition operator
	Matrix3x3 operator - (const Matrix3x3& lhs, const Matrix3x3& rhs);	//subtraction operator
	Matrix3x3 operator * (const float lhs, const Matrix3x3& rhs);		//scalar multiplication (scalar * matrix)
	Matrix3x3 operator * (const Matrix3x3& lhs, const float rhs);		//scalar multiplication (matrix * scalar)
	Matrix3x3 operator * (const Matrix3x3& lhs, const Matrix3x3& rhs);	//matrix multiplication (matrix * matrix)

	/*Sets the matrix to an identity matrix.
	[1, 0, 0]
	[0, 1, 0]
	[0, 0, 1]*/
	void SetIdentityMatrix(Matrix3x3& inputMatrix);

	/*Creates a 3x3 translation matrix (moving by translationX units along the x-axis and translationY units along the y-axis).
	[ 1, 0, translationX ]
	[ 0, 1, translationY ]
	[ 0, 0,        1     ]*/
	void CreateTranslationMatrix(Matrix3x3& resultMatrix, float translationX, float translationY);

	/*Creates a 3x3 scaling matrix (scaling by scaleX units along the x-axis and scaleY units along the y-axis).
	[ scaleX,    0,     0 ]
	[    0,   scaleY,   0 ]
	[    0,      0,     1 ]*/
	void CreateScalingMatrix(Matrix3x3& inputMatrix, float scaleX, float scaleY);

	/*Creates a 3x3 rotation matrix for a specified angle in radians.*/
	void CreateRadianRotationMatrix(Matrix3x3& inputMatrix, float radianAngle);

	/*Creates a 3x3 rotation matrix for a specified angle in degrees.*/
	void CreateDegreeRotationMatrix(Matrix3x3& inputMatrix, float degreeAngle);

	/*Computes the transpose of a 3x3 matrix.*/
	void ComputeTransposeMatrix(Matrix3x3& resultMatrix, const Matrix3x3& inputMatrix);

	/*This function computes the inverse of a 3x3 matrix*/
	void ComputeInverseMatrix(Matrix3x3* resultMatrix, const Matrix3x3& inputMatrix, float* determinant);
} //end Math namespace

#endif __MATRIX__