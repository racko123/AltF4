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

// Include string output library
#include <iostream>

#include <memory>           //for unique ptr
#include <cstddef>          //for size_t
#include <stdexcept>        //for exception
#include <initializer_list> //for initializer_list
#include <glm/glm.hpp>      //for glm::mat3

//===================//
//  DECLARATIONS
//===================//

class Matrix3x3
{
    public:
        using size_type = std::size_t;
        using raw_pointer = float*;
        using pointer = std::unique_ptr<float[]>;

        //Proxy class for the matrix
        class Proxy
        {
            public:
                //constructor for Proxy class
                Proxy(Matrix3x3& matrix, size_type row);

                //overload subscript operator to access matrix elements
                float& operator[] (size_type column);

            private:
                Matrix3x3& matrix_;        //reference to the matrix being accessed
                size_type proxy_row_;   //row index being accessed
        };

        //ConstProxy class for the matrix
        class ConstProxy
        {
            public:
                //constructor for ConstProxy class
                ConstProxy(Matrix3x3 const& matrix, size_type row);

                //overload const subscript operator to access matrix elements (read-only)
                float const& operator[](size_type column) const;

            private:
                const Matrix3x3& matrix_;  //const reference to the matrix being accessed
                size_type proxy_row_;   //row index being accessed
        };

        //default constructor
        Matrix3x3();                                                       

        //initializer list constructor
        Matrix3x3(std::initializer_list<std::initializer_list<float>>);

        //glm::mat3 constructor
        Matrix3x3(glm::mat3 const&);

        //copy constructor
        Matrix3x3(Matrix3x3 const& rhs);

        //move constructor
        Matrix3x3(Matrix3x3&& rhs) noexcept;

        //destructor
        ~Matrix3x3() = default;

        //copy assignment operator
        Matrix3x3& operator=(Matrix3x3 const& rhs);

        //move assignment operator
        Matrix3x3& operator=(Matrix3x3&& rhs) noexcept;

        //subscript operator
        Proxy operator[](size_type row);

        //const subscript operator
        ConstProxy operator[](size_type row) const;

        size_type row;      //number of rows
        size_type column;   //number of columns

        //implicit conversion to glm::mat3
        operator glm::mat3() const;

        //return raw pointer to data
        raw_pointer data() const;

    private:
        pointer data_;      //unique pointer to matrix data
};

/*This function prints the input matrix in the format shown
[1, 2, 3]
[4, 5, 6]
[7, 8, 9] */
std::ostream& operator<<(std::ostream& outputStream, const Matrix3x3& matrix);

//addition operator
Matrix3x3 operator+(const Matrix3x3& lhs, const Matrix3x3& rhs);

//subtraction operator
Matrix3x3 operator-(const Matrix3x3& lhs, const Matrix3x3& rhs);

//scalar multiplication (scalar * matrix)
Matrix3x3 operator*(const float lhs, const Matrix3x3& rhs);

//matrix multiplication (matrix * matrix)
Matrix3x3 operator*(const Matrix3x3& lhs, const Matrix3x3& rhs);

//matrix equality
bool operator==(const Matrix3x3& lhs, const Matrix3x3& rhs);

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

#endif// __MATRIX__