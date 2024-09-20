/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       matrix3x3.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for 3x3 matrix calculations.
\log        12/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "matrix3x3.hpp"

//===================//
//  DEFINITIONS
//===================//

#define PIOVER180		0.0174532925199432f
#define MATRIX_SIZE		3

namespace Engine
{
	Matrix3x3::Matrix3x3()
	{
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				matrix[row][column] = 0.0f;
			}
		}
	}

	//parameterised constructor with member initializer list
	Matrix3x3::Matrix3x3(float m00, float m01, float m02,
						 float m10, float m11, float m12,
						 float m20, float m21, float m22)
	: matrix {	{m00, m01, m02},
				{m10, m11, m12},
				{m20, m21, m22} } {}

	//assignment operators

	//compound addition assignment
	Matrix3x3& Matrix3x3::operator += (const Matrix3x3& other)
	{
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				matrix[row][column] += other.matrix[row][column];
			}
		}
		return *this;
	}

	//compound subtraction assignment
	Matrix3x3& Matrix3x3::operator -= (const Matrix3x3& other)
	{
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				matrix[row][column] -= other.matrix[row][column];
			}
		}
		return *this;
	}

	//compound scalar multiplication assignment
	Matrix3x3& Matrix3x3::operator *= (float scalar)
	{
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				matrix[row][column] *= scalar;
			}
		}
		return *this;
	}

	//unary negation
	Matrix3x3 Matrix3x3::operator -() const
	{
		Matrix3x3 resultMatrix;
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				resultMatrix.matrix[row][column] = -matrix[row][column];
			}
		}
		return resultMatrix;
	}

	//addition operator
	Matrix3x3 operator + (const Matrix3x3& lhs, const Matrix3x3& rhs)
	{
		Matrix3x3 resultMatrix;
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				float sum = lhs.GetMatrix(row, column) + rhs.GetMatrix(row, column);
				resultMatrix.SetMatrix(row, column, sum);
			}
		}
		return resultMatrix;
	}

	//subtraction operator
	Matrix3x3 operator - (const Matrix3x3& lhs, const Matrix3x3& rhs)
	{
		Matrix3x3 resultMatrix;
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				float result = lhs.GetMatrix(row, column) - rhs.GetMatrix(row, column);
				resultMatrix.SetMatrix(row, column, result);
			}
		}
		return resultMatrix;
	}

	//scalar multiplication (scalar * matrix)
	Matrix3x3 operator * (const float lhs, const Matrix3x3& rhs)
	{
		Matrix3x3 resultMatrix;
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				float result = lhs * rhs.GetMatrix(row, column);
				resultMatrix.SetMatrix(row, column, result);
			}
		}
		return resultMatrix;
	}

	//scalar multiplication (matrix * scalar)
	Matrix3x3 operator * (const Matrix3x3& lhs, const float rhs)
	{
		Matrix3x3 resultMatrix;
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				float result = lhs.GetMatrix(row, column) * rhs;
				resultMatrix.SetMatrix(row, column, result);
			}
		}
		return resultMatrix;
	}

	//matrix multiplication (matrix * matrix)
	Matrix3x3 operator * (const Matrix3x3& lhs, const Matrix3x3& rhs)
	{
		Matrix3x3 resultMatrix;
		for (unsigned int lhsRow = 0; lhsRow < MATRIX_SIZE; ++lhsRow)
		{
			for (unsigned int rhsColumn = 0; rhsColumn < MATRIX_SIZE; ++rhsColumn)
			{
				float sum = 0;
				for (unsigned int sharedIndex = 0; sharedIndex < MATRIX_SIZE; ++sharedIndex)
				{
					sum += lhs.GetMatrix(lhsRow, sharedIndex) * rhs.GetMatrix(sharedIndex, rhsColumn);
				}
				resultMatrix.SetMatrix(lhsRow, rhsColumn, sum);
			}
		}
		return resultMatrix;
	}

	/*Sets the matrix to an identity matrix.
	[1, 0, 0]
	[0, 1, 0]
	[0, 0, 1]*/
	void SetIdentityMatrix(Matrix3x3& inputMatrix)
	{
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				if (row == column)
				{
					inputMatrix.SetMatrix(row, column, 1.0f);
				}
				else
				{
					inputMatrix.SetMatrix(row, column, 0.0f);
				}
			}
		}
	}

	/*Creates a 3x3 translation matrix (moving by translationX units along the x-axis and translationY units along the y-axis).
	[ 1, 0, translationX ]
	[ 0, 1, translationY ]
	[ 0, 0,        1     ]*/
	void CreateTranslationMatrix(Matrix3x3& resultMatrix, float translationX, float translationY)
	{
		SetIdentityMatrix(resultMatrix);
		resultMatrix.SetMatrix(0, 2, translationX);
		resultMatrix.SetMatrix(1, 2, translationY);
	}

	/*Creates a 3x3 scaling matrix (scaling by scaleX units along the x-axis and scaleY units along the y-axis).
	[ scaleX,    0,     0 ]
	[    0,   scaleY,   0 ]
	[    0,      0,     1 ]*/
	void CreateScalingMatrix(Matrix3x3& inputMatrix, float scaleX, float scaleY)
	{
		SetIdentityMatrix(inputMatrix);
		inputMatrix.SetMatrix(0, 0, scaleX);
		inputMatrix.SetMatrix(1, 1, scaleY);
	}

	/*Creates a 3x3 rotation matrix for a specified angle in radians.*/
	void CreateRadianRotationMatrix(Matrix3x3& inputMatrix, float radianAngle)
	{
		SetIdentityMatrix(inputMatrix);

		float cosAngle = cos(radianAngle);
		float sinAngle = sin(radianAngle);

		inputMatrix.SetMatrix(0, 0, cosAngle);
		inputMatrix.SetMatrix(0, 1, -sinAngle);
		inputMatrix.SetMatrix(1, 0, sinAngle);
		inputMatrix.SetMatrix(1, 1, cosAngle);
	}

	/*Creates a 3x3 rotation matrix for a specified angle in degrees.*/
	void CreateDegreeRotationMatrix(Matrix3x3& inputMatrix, float degreeAngle)
	{
		float radianAngle = degreeAngle * PIOVER180;
		CreateRadianRotationMatrix(inputMatrix, radianAngle);
	}
	
	/*Computes the transpose of a 3x3 matrix.*/
	void ComputeTransposeMatrix(Matrix3x3& resultMatrix, const Matrix3x3& inputMatrix)
	{
		for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
		{
			for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
			{
				resultMatrix.SetMatrix(column, row, inputMatrix.GetMatrix(row,column));
			}
		}
	}

	/*Computes the inverse of a 3x3 matrix*/
	void ComputeInverseMatrix(Matrix3x3* resultMatrix, const Matrix3x3& inputMatrix, float* determinant)
	{
		float main_diagonals = (inputMatrix.GetMatrix(0, 0) *  inputMatrix.GetMatrix(1, 1) * inputMatrix.GetMatrix(2, 2) +
								inputMatrix.GetMatrix(1, 0) * inputMatrix.GetMatrix(2, 1) * inputMatrix.GetMatrix(0, 2) +
								inputMatrix.GetMatrix(0, 1) * inputMatrix.GetMatrix(1, 2) * inputMatrix.GetMatrix(2, 0));

		float anti_diagonals = (inputMatrix.GetMatrix(2, 0) * inputMatrix.GetMatrix(1, 1) * inputMatrix.GetMatrix(0, 2) +
								inputMatrix.GetMatrix(1, 0) * inputMatrix.GetMatrix(0, 1) * inputMatrix.GetMatrix(2, 2) +
								inputMatrix.GetMatrix(0, 0) * inputMatrix.GetMatrix(2, 1) * inputMatrix.GetMatrix(1, 2));

		*determinant = main_diagonals - anti_diagonals;

		if (*determinant == 0)
		{
			*resultMatrix = Matrix3x3();
		}
		else
		{
			Matrix3x3 cofactor;
			cofactor.SetMatrix(0, 0, ((inputMatrix.GetMatrix(1, 1) * inputMatrix.GetMatrix(2, 2))) - ((inputMatrix.GetMatrix(1, 2) * inputMatrix.GetMatrix(2, 1))));
			cofactor.SetMatrix(0, 1, -((inputMatrix.GetMatrix(1, 0) * inputMatrix.GetMatrix(2, 2))) + ((inputMatrix.GetMatrix(1, 2) * inputMatrix.GetMatrix(2, 0))));
			cofactor.SetMatrix(0, 2, ((inputMatrix.GetMatrix(1, 0) * inputMatrix.GetMatrix(2, 1))) - ((inputMatrix.GetMatrix(1, 1) * inputMatrix.GetMatrix(2, 0))));
			cofactor.SetMatrix(1, 0, -((inputMatrix.GetMatrix(0, 1) * inputMatrix.GetMatrix(2, 2))) + ((inputMatrix.GetMatrix(0, 2) * inputMatrix.GetMatrix(2, 1))));
			cofactor.SetMatrix(1, 1, ((inputMatrix.GetMatrix(0, 0) * inputMatrix.GetMatrix(2, 2))) - ((inputMatrix.GetMatrix(0, 2) * inputMatrix.GetMatrix(2, 0))));
			cofactor.SetMatrix(1, 2, -((inputMatrix.GetMatrix(0, 0) * inputMatrix.GetMatrix(2, 1))) + ((inputMatrix.GetMatrix(0, 1) * inputMatrix.GetMatrix(2, 0))));
			cofactor.SetMatrix(2, 0, ((inputMatrix.GetMatrix(0, 1) * inputMatrix.GetMatrix(1, 2))) - ((inputMatrix.GetMatrix(0, 2) * inputMatrix.GetMatrix(1, 1))));
			cofactor.SetMatrix(2, 1, -((inputMatrix.GetMatrix(0, 0) * inputMatrix.GetMatrix(1, 2))) + ((inputMatrix.GetMatrix(0, 2) * inputMatrix.GetMatrix(1, 0))));
			cofactor.SetMatrix(2, 2, ((inputMatrix.GetMatrix(0, 0) * inputMatrix.GetMatrix(1, 1))) - ((inputMatrix.GetMatrix(0, 1) * inputMatrix.GetMatrix(1, 0))));

			Matrix3x3 temp;
			for (int i = 0; i < 3; ++i) {
				for (int j = 0; j < 3; ++j) {
					temp.SetMatrix(i, j, cofactor.GetMatrix(i, j) * (1 / *determinant));
				}
			}
			ComputeTransposeMatrix(*resultMatrix, temp);
		}
	}
} //end Math namespace