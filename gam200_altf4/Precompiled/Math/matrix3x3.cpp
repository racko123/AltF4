/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       matrix3x3.cpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file includes function definitions for 3x3 matrix calculations.
            It contains the implementation of the Matrix class and its associated Proxy classes.
\log        12/09/24 - Created file
*/
//========================================================================================//

//===================//
//  HEADERS
//===================//

// Main header
#include "matrix3x3.hpp"

#define PIOVER180		    0.0174532925199432f
#define MATRIX_SIZE		    3
#define NUMBER_OF_ELEMENTS  9

//===================//
//  DEFINITIONS
//===================//

/* Definition for Proxy Class */

//constructor for proxy class
Matrix::Proxy::Proxy(Matrix& matrix, size_type row) : matrix_(matrix), proxy_row_(row) {}

float& Matrix::Proxy::operator[](size_type column)
{
	return matrix_.data_[proxy_row_ * matrix_.column + column]; //computes the linear index for accessing the element in the 1D array
}


/* Definition for ConstProxy Class */

//constructor for constproxy class
Matrix::ConstProxy::ConstProxy(Matrix const& matrix, size_type row)
	: matrix_(matrix), proxy_row_(row) {}

float const& Matrix::ConstProxy::operator[](size_type column) const
{
	return matrix_.data_[proxy_row_ * matrix_.column + column]; //computes the linear index for accessing the element in the 1D array
}


/* Definition for Matrix Class */

//default constructor for matrix class
Matrix::Matrix()
    : row(MATRIX_SIZE),                                     //initialize row to 3
      column(MATRIX_SIZE),                                  //initialize column to 3 
      data_(std::make_unique<float[]>(NUMBER_OF_ELEMENTS))  //sets dynamically allocated 1d array to 9
{
    for (size_type i = 0; i < NUMBER_OF_ELEMENTS; ++i)      //iterate through all elements of the 1d array
    {
        data_[i] = 0.f;                                     //sets data_[i] to default value of 0.f
    }
}

//copy constructor for matrix class
Matrix::Matrix(const Matrix& rhs)
    : row(rhs.row),                                         //set row_ to rhs.row
      column(rhs.column),                                   //set column_ to rhs.column
      data_(std::make_unique<float[]>(NUMBER_OF_ELEMENTS))  //data takes ownership of rhs.data
{
    for (size_type i = 0; i < NUMBER_OF_ELEMENTS; ++i)      //iterate through all elements of the 1d array
    {
        data_[i] = rhs.data_[i];                            //set data_[i] to rhs.data[i]
    }
}

//move constructor for matrix class
Matrix::Matrix(Matrix&& rhs) noexcept
    : row(rhs.row), column(rhs.column), data_(std::move(rhs.data_))
{
    rhs.row = 0;
    rhs.column = 0;
}

//constructor for matrix class using initializer list
Matrix::Matrix(std::initializer_list<std::initializer_list<float>> init) 
{
    row = MATRIX_SIZE;
    column = MATRIX_SIZE;
    data_ = std::make_unique<float[]>(NUMBER_OF_ELEMENTS);

    size_type i = 0;
    for (const auto& row : init) 
    {
        size_type j = 0;
        for (const auto& val : row) 
        {
            data_[i * column + j] = val;
            ++j;
        }
        ++i;
    }
}

//copy assignment operator for matrix class 
Matrix& Matrix::operator=(Matrix const& rhs)
{
    if (this != &rhs)
    {
        Matrix temp(rhs);
        std::swap(row, temp.row);
        std::swap(column, temp.column);
        std::swap(data_, temp.data_);
    }
    return *this;
}

//move assignment operator for matrix class
Matrix& Matrix::operator=(Matrix&& rhs) noexcept
{
    if (this != &rhs)
    {
        std::swap(row, rhs.row);
        std::swap(column, rhs.column);
        std::swap(data_, rhs.data_);
    }
    return *this;
}


Matrix::Proxy Matrix::operator[](size_type row) { return Proxy(*this, row); }

Matrix::ConstProxy Matrix::operator[](size_type row) const { return ConstProxy(*this, row); }


//addition operator
Matrix operator+(const Matrix& lhs, const Matrix& rhs)
{
    //check if dimensions of both matrices are the same. If they're not, then throw runtime_error exception
    if ((lhs.row != rhs.row) || (lhs.column != rhs.column)) 
    {
        throw std::runtime_error("Cannot perform addition as operands for matrix subtraction do not have the same dimensions.");
    }

    Matrix result;

    //iterate through the rows and columns of the matrices to perform addition
    for (Matrix::size_type row = 0; row < lhs.row; row++) 
    {
        for (Matrix::size_type column = 0; column < lhs.column; column++)
        {
            result[row][column] = lhs[row][column] + rhs[row][column];
        }
    }
    return result;
}

//subtraction operator
Matrix operator-(const Matrix& lhs, const Matrix& rhs)
{
    //check if dimensions of both matrices are the same
    //if they're not, then throw runtime_error exception
    if ((lhs.row != rhs.row) || lhs.column != rhs.column) 
    {
        throw std::runtime_error("Cannot perform subtraction as operands for matrix subtraction do not have the same dimensions.");
    }

    Matrix result;

    //iterate through the rows and columns of the matrices to perform subtraction
    for (Matrix::size_type row = 0; row < lhs.row; row++) 
    {
        for (Matrix::size_type column = 0; column < lhs.column; column++)
        {
            result[row][column] = lhs[row][column] - rhs[row][column];
        }
    }
    return result;
}

//scalar multiplication (scalar * matrix)
Matrix operator*(const float lhs, const Matrix& rhs)
{
    Matrix result;
    for (Matrix::size_type row = 0; row < rhs.row; row++) 
    {
        for (Matrix::size_type column = 0; column < rhs.column; column++)
        {
            result[row][column] = lhs * rhs[row][column];
        }
    }
    return result;
}

//scalar multiplication (matrix * scalar)
Matrix operator*(const Matrix& lhs, const float rhs)
{
    Matrix result;
    for (Matrix::size_type row = 0; row < lhs.row; row++) 
    {
        for (Matrix::size_type column = 0; column < lhs.column; column++)
        {
            result[row][column] = rhs * lhs[row][column];
        }
    }
    return result;
}

//matrix multiplication (matrix * matrix)
Matrix operator*(const Matrix& lhs, const Matrix& rhs)
{
    //check if no. of columns of lhs is the same as the no. of rows of rhs
    //if it's not, then throw runtime_error exception
    if (lhs.column != rhs.row)
    {
        throw std::runtime_error("Cannot perform multiplication as number of columns in left operand does not match number of rows in right operand.");
    }
    Matrix result;
    for (Matrix::size_type i = 0; i < lhs.row; ++i) 
    {
        for (Matrix::size_type j = 0; j < rhs.column; ++j) 
        {
            result[i][j] = 0.0f; // Initialize to zero
            for (Matrix::size_type k = 0; k < lhs.column; ++k) 
            {
                result[i][j] += lhs[i][k] * rhs[k][j];
            }
        }
    }
    return result;
}

//matrix equality: checks if both matrices are equal
bool operator==(const Matrix& lhs, const Matrix& rhs)
{
    if (lhs.row != rhs.row || lhs.column != rhs.column)
        return false;

    for (Matrix::size_type row = 0; row < lhs.row; ++row)
    {
        for (Matrix::size_type column = 0; column < lhs.column; ++column)
        {
            if (lhs[row][column] != rhs[row][column])
            {
                return false;
            }
        }
    }
    return true;
}


/*Sets the matrix to an identity matrix.
[1, 0, 0]
[0, 1, 0]
[0, 0, 1]*/
void SetIdentityMatrix(Matrix& inputMatrix)
{
	for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
	{
		for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
		{
			if (row == column)
			{
                inputMatrix[row][column] = 1.0f;
			}
			else
			{
                inputMatrix[row][column] = 0.0f;
			}
		}
	}
}

/*Creates a 3x3 translation matrix (moving by translationX units along the x-axis and translationY units along the y-axis).
[ 1, 0, translationX ]
[ 0, 1, translationY ]
[ 0, 0,        1     ]*/
void CreateTranslationMatrix(Matrix& resultMatrix, float translationX, float translationY)
{
	SetIdentityMatrix(resultMatrix);
    resultMatrix[0][2] = translationX;
    resultMatrix[1][2] = translationY;
}

/*Creates a 3x3 scaling matrix (scaling by scaleX units along the x-axis and scaleY units along the y-axis).
[ scaleX,    0,     0 ]
[    0,   scaleY,   0 ]
[    0,      0,     1 ]*/
void CreateScalingMatrix(Matrix& inputMatrix, float scaleX, float scaleY)
{
	SetIdentityMatrix(inputMatrix);
    inputMatrix[0][0] = scaleX;
    inputMatrix[1][1] = scaleY;
}

/*Creates a 3x3 rotation matrix for a specified angle in radians.*/
void CreateRadianRotationMatrix(Matrix& inputMatrix, float radianAngle)
{
	SetIdentityMatrix(inputMatrix);

	float cosAngle = cos(radianAngle);
	float sinAngle = sin(radianAngle);

    inputMatrix[0][0] = cosAngle;
    inputMatrix[0][1] = -sinAngle;
    inputMatrix[1][0] = sinAngle;
    inputMatrix[1][1] = cosAngle;
}

/*Creates a 3x3 rotation matrix for a specified angle in degrees.*/
void CreateDegreeRotationMatrix(Matrix& inputMatrix, float degreeAngle)
{
	float radianAngle = degreeAngle * PIOVER180;
	CreateRadianRotationMatrix(inputMatrix, radianAngle);
}

//Computes the transpose of a 3x3 matrix.
void ComputeTransposeMatrix(Matrix& resultMatrix, const Matrix& inputMatrix)
{
	for (unsigned int row = 0; row < MATRIX_SIZE; ++row)
	{
		for (unsigned int column = 0; column < MATRIX_SIZE; ++column)
		{
            resultMatrix[column][row] = inputMatrix[row][column];
		}
	}
}

//Computes the inverse of a 3x3 matrix
void ComputeInverseMatrix(Matrix* resultMatrix, const Matrix& inputMatrix, float* determinant)
{
    float main_diagonals = (inputMatrix[0][0] * inputMatrix[1][1] * inputMatrix[2][2] +
                            inputMatrix[1][0] * inputMatrix[2][1] * inputMatrix[0][2] +
                            inputMatrix[0][1] * inputMatrix[1][2] * inputMatrix[2][0]);

    float anti_diagonals = (inputMatrix[2][0] * inputMatrix[1][1] * inputMatrix[0][2] +
                            inputMatrix[1][0] * inputMatrix[0][1] * inputMatrix[2][2] +
                            inputMatrix[0][0] * inputMatrix[2][1] * inputMatrix[1][2]);

	*determinant = main_diagonals - anti_diagonals;

	if (*determinant == 0)
	{
		throw "Determinant is 0, inverse matrix doesn't exist.";
	}
	else
	{
		Matrix cofactor;
        cofactor[0][0] = (inputMatrix[1][1] * inputMatrix[2][2]) - (inputMatrix[1][2] * inputMatrix[2][1]);
        cofactor[0][1] = -((inputMatrix[1][0] * inputMatrix[2][2]) - (inputMatrix[1][2] * inputMatrix[2][0]));
        cofactor[0][2] = (inputMatrix[1][0] * inputMatrix[2][1]) - (inputMatrix[1][1] * inputMatrix[2][0]);
        cofactor[1][0] = -((inputMatrix[0][1] * inputMatrix[2][2]) - (inputMatrix[0][2] * inputMatrix[2][1]));
        cofactor[1][1] = (inputMatrix[0][0] * inputMatrix[2][2]) - (inputMatrix[0][2] * inputMatrix[2][0]);
        cofactor[1][2] = -((inputMatrix[0][0] * inputMatrix[2][1]) - (inputMatrix[0][1] * inputMatrix[2][0]));
        cofactor[2][0] = (inputMatrix[0][1] * inputMatrix[1][2]) - (inputMatrix[0][2] * inputMatrix[1][1]);
        cofactor[2][1] = -((inputMatrix[0][0] * inputMatrix[1][2]) - (inputMatrix[0][2] * inputMatrix[1][0]));
        cofactor[2][2] = (inputMatrix[0][0] * inputMatrix[1][1]) - (inputMatrix[0][1] * inputMatrix[1][0]);

        Matrix temp;
		for (int i = 0; i < MATRIX_SIZE; ++i) {
			for (int j = 0; j < MATRIX_SIZE; ++j) {
                temp[i][j] = cofactor[i][j] * (1 / *determinant);
			}
		}
		ComputeTransposeMatrix(*resultMatrix, temp);
	}
}