/*========================================================================================//
|  All content © 2024/2025 DigiPen Institute of Technology Singapore. All rights reserved. |
//========================================================================================*/
/*!
\file       matrix3x3.hpp
\author     Ang Zi Hui (a.zihui@digipen.edu)
\brief      This file contains function declarations for 3x3 matrix calculations with float
            precision. It includes basic matrix operations, along with element access through
            a proxy mechanism. The class includes methods for creating common transformation
            matrices (identity, translation, scaling, rotation) and utility functions.
\log        12/09/24 - Created file
            28/09/24 - Added proxy classes for efficient access to matrix elements.
*/
//========================================================================================//

// Header Guard
#ifndef __MATRIX__ 
#define __MATRIX__

//===================//
//  HEADERS
//===================//

// Include math library
#include <cmath>

#include <memory>           //for unique ptr
#include <cstddef>          //for size_t
#include <stdexcept>        //for exception
#include <initializer_list> //for initializer_list

//===================//
//  DECLARATIONS
//===================//

class Matrix
{
    public:
        using size_type = std::size_t;
        using pointer = std::unique_ptr<float[]>;

        //Proxy class for the matrix
        class Proxy
        {
            public:
                //constructor for Proxy class
                Proxy(Matrix& matrix, size_type row);

                //overload subscript operator to access matrix elements
                float& operator[] (size_type column);

            private:
                Matrix& matrix_;        //reference to the matrix being accessed
                size_type proxy_row_;   //row index being accessed
        };

        //ConstProxy class for the matrix
        class ConstProxy
        {
            public:
                //constructor for ConstProxy class
                ConstProxy(Matrix const& matrix, size_type row);

                //overload const subscript operator to access matrix elements (read-only)
                float const& operator[](size_type column) const;

            private:
                const Matrix& matrix_;  //const reference to the matrix being accessed
                size_type proxy_row_;   //row index being accessed
        };

        //default constructor
        Matrix();                                                       

        //initializer list constructor
        Matrix(std::initializer_list<std::initializer_list<float>>);

        //copy constructor
        Matrix(Matrix const& rhs);

        //move constructor
        Matrix(Matrix&& rhs) noexcept;

        //destructor
        ~Matrix() = default;

        //copy assignment operator
        Matrix& operator=(Matrix const& rhs);

        //move assignment operator
        Matrix& operator=(Matrix&& rhs) noexcept;

        //subscript operator
        Proxy operator[](size_type row);

        //const subscript operator
        ConstProxy operator[](size_type row) const;

        size_type row;      //number of rows
        size_type column;   //number of columns

    private:
        pointer data_;      //unique pointer to matrix data
};

//addition operator
Matrix operator+(const Matrix& lhs, const Matrix& rhs);

//subtraction operator
Matrix operator-(const Matrix& lhs, const Matrix& rhs);

//scalar multiplication (scalar * matrix)
Matrix operator*(const float lhs, const Matrix& rhs);

//matrix multiplication (matrix * matrix)
Matrix operator*(const Matrix& lhs, const Matrix& rhs);

//matrix equality
bool operator==(const Matrix& lhs, const Matrix& rhs);

/*Sets the matrix to an identity matrix.
[1, 0, 0]
[0, 1, 0]
[0, 0, 1]*/
void SetIdentityMatrix(Matrix& inputMatrix);

/*Creates a 3x3 translation matrix (moving by translationX units along the x-axis and translationY units along the y-axis).
[ 1, 0, translationX ]
[ 0, 1, translationY ]
[ 0, 0,        1     ]*/
void CreateTranslationMatrix(Matrix& resultMatrix, float translationX, float translationY);

/*Creates a 3x3 scaling matrix (scaling by scaleX units along the x-axis and scaleY units along the y-axis).
[ scaleX,    0,     0 ]
[    0,   scaleY,   0 ]
[    0,      0,     1 ]*/
void CreateScalingMatrix(Matrix& inputMatrix, float scaleX, float scaleY);

/*Creates a 3x3 rotation matrix for a specified angle in radians.*/
void CreateRadianRotationMatrix(Matrix& inputMatrix, float radianAngle);

/*Creates a 3x3 rotation matrix for a specified angle in degrees.*/
void CreateDegreeRotationMatrix(Matrix& inputMatrix, float degreeAngle);

/*Computes the transpose of a 3x3 matrix.*/
void ComputeTransposeMatrix(Matrix& resultMatrix, const Matrix& inputMatrix);

/*This function computes the inverse of a 3x3 matrix*/
void ComputeInverseMatrix(Matrix* resultMatrix, const Matrix& inputMatrix, float* determinant);

#endif// __MATRIX__