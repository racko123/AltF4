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
Matrix3x3::Proxy::Proxy(Matrix3x3& matrix, size_type numRow) : matrix_(matrix), proxy_row_(numRow) {}

float& Matrix3x3::Proxy::operator[](size_type numColumn)
{
	return matrix_.data_[proxy_row_ * matrix_.column + numColumn]; //computes the linear index for accessing the element in the 1D array
}


/* Definition for ConstProxy Class */

//constructor for constproxy class
Matrix3x3::ConstProxy::ConstProxy(Matrix3x3 const& matrix, size_type numRow)
	: matrix_(matrix), proxy_row_(numRow) {}

float const& Matrix3x3::ConstProxy::operator[](size_type numColumn) const
{
	return matrix_.data_[proxy_row_ * matrix_.column + numColumn]; //computes the linear index for accessing the element in the 1D array
}


/* Definition for Matrix Class */

//default constructor for matrix class
Matrix3x3::Matrix3x3()
    : row(MATRIX_SIZE),                                     //initialize row to 3
      column(MATRIX_SIZE),                                  //initialize column to 3 
      data_(std::make_unique<float[]>(NUMBER_OF_ELEMENTS))  //sets dynamically allocated 1d array to 9
{
    for (size_type element = 0; element < NUMBER_OF_ELEMENTS; ++element) //iterate through all elements of the 1d arra
    {
        data_[element] = 0.f;                                     //sets data_[i] to default value of 0.f
    }
}

//copy constructor for matrix class
Matrix3x3::Matrix3x3(const Matrix3x3& rhs)
    : row(rhs.row),                                         //set row_ to rhs.row
      column(rhs.column),                                   //set column_ to rhs.column
      data_(std::make_unique<float[]>(NUMBER_OF_ELEMENTS))  //data takes ownership of rhs.data
{
    for (size_type element = 0; element < NUMBER_OF_ELEMENTS; ++element) //iterate through all elements of the 1d array
    {
        data_[element] = rhs.data_[element];                            //set data_[i] to rhs.data[i]
    }
}

//move constructor for matrix class
Matrix3x3::Matrix3x3(Matrix3x3&& rhs) noexcept
    : row(rhs.row), column(rhs.column), data_(std::move(rhs.data_))
{
    rhs.row = 0;
    rhs.column = 0;
}

//constructor for matrix class using initializer list
Matrix3x3::Matrix3x3(std::initializer_list<std::initializer_list<float>> init) 
{
    row = MATRIX_SIZE;
    column = MATRIX_SIZE;
    data_ = std::make_unique<float[]>(NUMBER_OF_ELEMENTS);

    size_type i = 0;
    for (const auto& rowNum : init)
    {
        size_type j = 0;
        for (const auto& val : rowNum) 
        {
            data_[i * column + j] = val;
            ++j;
        }
        ++i;
    }
}

Matrix3x3::Matrix3x3(glm::mat3 const& init)
{
    row = MATRIX_SIZE;
    column = MATRIX_SIZE;
    data_ = std::make_unique<float[]>(NUMBER_OF_ELEMENTS);

    for (int i = 0; i < MATRIX_SIZE; ++i)
    {
        for (int j = 0; j < MATRIX_SIZE; ++j)
        {
            data_[i * column + j] = init[j][i];
        }
    }
}

//copy assignment operator for matrix class 
Matrix3x3& Matrix3x3::operator=(Matrix3x3 const& rhs)
{
    if (this != &rhs)
    {
        Matrix3x3 temp(rhs);
        std::swap(row, temp.row);
        std::swap(column, temp.column);
        std::swap(data_, temp.data_);
    }
    return *this;
}

//move assignment operator for matrix class
Matrix3x3& Matrix3x3::operator=(Matrix3x3&& rhs) noexcept
{
    if (this != &rhs)
    {
        std::swap(row, rhs.row);
        std::swap(column, rhs.column);
        std::swap(data_, rhs.data_);
    }
    return *this;
}


Matrix3x3::Proxy Matrix3x3::operator[](size_type rowNum) { return Proxy(*this, rowNum); }

Matrix3x3::ConstProxy Matrix3x3::operator[](size_type rowNum) const { return ConstProxy(*this, rowNum); }

Matrix3x3::operator glm::mat3() const
{
    glm::mat3 mat;
    for (int i = 0; i < MATRIX_SIZE; ++i)
    {
        for (int j = 0; j < MATRIX_SIZE; ++j)
        {
            mat[i][j] = data_[j * MATRIX_SIZE + i];
        }
    }
    return mat;
}

Matrix3x3::raw_pointer Matrix3x3::data() const
{
    return data_.get();
}

//This function prints the input matrix.
std::ostream& operator<<(std::ostream& outputStream, const Matrix3x3& matrix) 
{
    //iterate through the rows of the matrix
    for (Matrix3x3::size_type row = 0; row < 3; ++row)
    {
        outputStream << "[ ";

        //iterate through each column of the current row of the matrix
        for (Matrix3x3::size_type column = 0; column < 3; ++column)
        {
            outputStream << matrix[row][column];   //print the element
            if (column < 2)             //if the current column number is less than 2, (this avoids printing after the last column)
            { outputStream << ", "; }   //print a comma and a space
        }
        outputStream << " ]" << std::endl;
    }
    return outputStream;
}

//addition operator
Matrix3x3 operator+(const Matrix3x3& lhs, const Matrix3x3& rhs)
{
    //check if dimensions of both matrices are the same. If they're not, then throw runtime_error exception
    if ((lhs.row != rhs.row) || (lhs.column != rhs.column)) 
    {
        throw std::runtime_error("Cannot perform addition as operands for matrix subtraction do not have the same dimensions.");
    }

    Matrix3x3 result;

    //iterate through the rows and columns of the matrices to perform addition
    for (Matrix3x3::size_type rowNum = 0; rowNum < lhs.row; rowNum++)
    {
        for (Matrix3x3::size_type columnNum = 0; columnNum < lhs.column; columnNum++)
        {
            result[rowNum][columnNum] = lhs[rowNum][columnNum] + rhs[rowNum][columnNum];
        }
    }
    return result;
}

//subtraction operator
Matrix3x3 operator-(const Matrix3x3& lhs, const Matrix3x3& rhs)
{
    //check if dimensions of both matrices are the same
    //if they're not, then throw runtime_error exception
    if ((lhs.row != rhs.row) || lhs.column != rhs.column) 
    {
        throw std::runtime_error("Cannot perform subtraction as operands for matrix subtraction do not have the same dimensions.");
    }

    Matrix3x3 result;

    //iterate through the rows and columns of the matrices to perform subtraction
    for (Matrix3x3::size_type rowNum = 0; rowNum < lhs.row; rowNum++)
    {
        for (Matrix3x3::size_type columnNum = 0; columnNum < lhs.column; columnNum++)
        {
            result[rowNum][columnNum] = lhs[rowNum][columnNum] - rhs[rowNum][columnNum];
        }
    }
    return result;
}

//scalar multiplication (scalar * matrix)
Matrix3x3 operator*(const float lhs, const Matrix3x3& rhs)
{
    Matrix3x3 result;
    for (Matrix3x3::size_type rowNum = 0; rowNum < rhs.row; rowNum++)
    {
        for (Matrix3x3::size_type columnNum = 0; columnNum < rhs.column; columnNum++)
        {
            result[rowNum][columnNum] = lhs * rhs[rowNum][columnNum];
        }
    }
    return result;
}

//scalar multiplication (matrix * scalar)
Matrix3x3 operator*(const Matrix3x3& lhs, const float rhs)
{
    Matrix3x3 result;
    for (Matrix3x3::size_type rowNum = 0; rowNum < lhs.row; rowNum++)
    {
        for (Matrix3x3::size_type columnNum = 0; columnNum < lhs.column; columnNum++)
        {
            result[rowNum][columnNum] = rhs * lhs[rowNum][columnNum];
        }
    }
    return result;
}

//matrix multiplication (matrix * matrix)
Matrix3x3 operator*(const Matrix3x3& lhs, const Matrix3x3& rhs)
{
    //check if no. of columns of lhs is the same as the no. of rows of rhs
    //if it's not, then throw runtime_error exception
    if (lhs.column != rhs.row)
    {
        throw std::runtime_error("Cannot perform multiplication as number of columns in left operand does not match number of rows in right operand.");
    }
    Matrix3x3 result;
    for (Matrix3x3::size_type i = 0; i < lhs.row; ++i) 
    {
        for (Matrix3x3::size_type j = 0; j < rhs.column; ++j) 
        {
            result[i][j] = 0.0f; // Initialize to zero
            for (Matrix3x3::size_type k = 0; k < lhs.column; ++k) 
            {
                result[i][j] += lhs[i][k] * rhs[k][j];
            }
        }
    }
    return result;
}

//matrix equality: checks if both matrices are equal
bool operator==(const Matrix3x3& lhs, const Matrix3x3& rhs)
{
    if (lhs.row != rhs.row || lhs.column != rhs.column)
        return false;

    for (Matrix3x3::size_type rowNum = 0; rowNum < lhs.row; ++rowNum)
    {
        for (Matrix3x3::size_type columnNum = 0; columnNum < lhs.column; ++columnNum)
        {
            if (lhs[rowNum][columnNum] != rhs[rowNum][columnNum])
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
void SetIdentityMatrix(Matrix3x3& inputMatrix)
{
	for (unsigned int rowNum = 0; rowNum < MATRIX_SIZE; ++rowNum)
	{
		for (unsigned int columnNum = 0; columnNum < MATRIX_SIZE; ++columnNum)
		{
			if (rowNum == columnNum)
			{
                inputMatrix[rowNum][columnNum] = 1.0f;
			}
			else
			{
                inputMatrix[rowNum][columnNum] = 0.0f;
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
    resultMatrix[0][2] = translationX;
    resultMatrix[1][2] = translationY;
}

/*Creates a 3x3 scaling matrix (scaling by scaleX units along the x-axis and scaleY units along the y-axis).
[ scaleX,    0,     0 ]
[    0,   scaleY,   0 ]
[    0,      0,     1 ]*/
void CreateScalingMatrix(Matrix3x3& inputMatrix, float scaleX, float scaleY)
{
	SetIdentityMatrix(inputMatrix);
    inputMatrix[0][0] = scaleX;
    inputMatrix[1][1] = scaleY;
}

/*Creates a 3x3 rotation matrix for a specified angle in radians.*/
void CreateRadianRotationMatrix(Matrix3x3& inputMatrix, float radianAngle)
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
void CreateDegreeRotationMatrix(Matrix3x3& inputMatrix, float degreeAngle)
{
	float radianAngle = degreeAngle * PIOVER180;
	CreateRadianRotationMatrix(inputMatrix, radianAngle);
}

//Computes the transpose of a 3x3 matrix.
void ComputeTransposeMatrix(Matrix3x3& resultMatrix, const Matrix3x3& inputMatrix)
{
	for (unsigned int rowNum = 0; rowNum < MATRIX_SIZE; ++rowNum)
	{
		for (unsigned int columnNum = 0; columnNum < MATRIX_SIZE; ++columnNum)
		{
            resultMatrix[columnNum][rowNum] = inputMatrix[rowNum][columnNum];
		}
	}
}

//Computes the inverse of a 3x3 matrix
void ComputeInverseMatrix(Matrix3x3* resultMatrix, const Matrix3x3& inputMatrix, float* determinant)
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
		Matrix3x3 cofactor;
        cofactor[0][0] = (inputMatrix[1][1] * inputMatrix[2][2]) - (inputMatrix[1][2] * inputMatrix[2][1]);
        cofactor[0][1] = -((inputMatrix[1][0] * inputMatrix[2][2]) - (inputMatrix[1][2] * inputMatrix[2][0]));
        cofactor[0][2] = (inputMatrix[1][0] * inputMatrix[2][1]) - (inputMatrix[1][1] * inputMatrix[2][0]);
        cofactor[1][0] = -((inputMatrix[0][1] * inputMatrix[2][2]) - (inputMatrix[0][2] * inputMatrix[2][1]));
        cofactor[1][1] = (inputMatrix[0][0] * inputMatrix[2][2]) - (inputMatrix[0][2] * inputMatrix[2][0]);
        cofactor[1][2] = -((inputMatrix[0][0] * inputMatrix[2][1]) - (inputMatrix[0][1] * inputMatrix[2][0]));
        cofactor[2][0] = (inputMatrix[0][1] * inputMatrix[1][2]) - (inputMatrix[0][2] * inputMatrix[1][1]);
        cofactor[2][1] = -((inputMatrix[0][0] * inputMatrix[1][2]) - (inputMatrix[0][2] * inputMatrix[1][0]));
        cofactor[2][2] = (inputMatrix[0][0] * inputMatrix[1][1]) - (inputMatrix[0][1] * inputMatrix[1][0]);

        Matrix3x3 temp;
		for (int rowNum = 0; rowNum < MATRIX_SIZE; ++rowNum)
        {
			for (int columnNum = 0; columnNum < MATRIX_SIZE; ++columnNum)
            {
                temp[rowNum][columnNum] = cofactor[rowNum][columnNum] * (1 / *determinant);
			}
		}
		ComputeTransposeMatrix(*resultMatrix, temp);
	}
}