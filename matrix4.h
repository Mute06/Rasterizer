#ifndef RASTERIZER_MATRIX4_H
#define RASTERIZER_MATRIX4_H
#include "vec4.h"
#include <cmath>
#include <iostream>

struct Matrix4 {
    double m[4][4] = {};

    Matrix4() = default;

    double& operator()(int row, int col) {
        return m[row][col];
    }
    const double& operator()(int row, int col) const {
        return m[row][col];
    }

    Matrix4 operator*(const Matrix4& other) const {
        Matrix4 result;

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                for (int k = 0; k < 4; k++) {
                    result.m[i][j] += m[i][k] * other.m[k][j];
                }
            }
        }

        return result;
    }

    Vec4 operator*(const Vec4& v) const {
        return Vec4(
            m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z + m[0][3] * v.w,

            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z + m[1][3] * v.w,

            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z + m[2][3] * v.w,

            m[3][0] * v.x + m[3][1] * v.y + m[3][2] * v.z + m[3][3] * v.w
        );
    }

    Matrix4 Transpose() const {
        Matrix4 result;
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                result.m[i][j] = m[j][i];
            }
        }
        return result;
    }

    static Matrix4 RotationX(Vec3 axis) {
        double d = std::hypot(axis.y, axis.z); // d = sqrt(y2+z2)

        double cos = axis.z / d;
        double sin = axis.y / d;

        Matrix4 R;

        R(0,0) = 1;
        R(1,1) = cos;
        R(1,2) = -sin;
        R(2,1) = sin;
        R(2,2) = cos;
        R(3,3) = 1;

        return R;
    }

    //R(-B)
    static Matrix4 RotationY(Vec3 axis) {
        double a = axis.x;
        double b = axis.y;
        double c = axis.z;

        double cos = std::hypot(b,c);
        double sin = a;

        Matrix4 R;

        R(0,0) = cos;
        R(0,2) = -sin;
        R(1,1) = 1;
        R(2,0) = sin;
        R(2,2) = cos;
        R(3,3) = 1;

        return R;
    }

    //Angle should be in radians
    static Matrix4 RotationZ(double theta) {

        double cos = std::cos(theta);
        double sin = std::sin(theta);


        Matrix4 R;

        R(0,0) = cos;
        R(0,1)= -sin;
        R(1,0) = sin;
        R(1,1) = cos;
        R(2,2) = 1;
        R(3,3) = 1;

        return R;
    }

    void Print() const {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                std::cout << m[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

    static constexpr Matrix4 Identity() {
        Matrix4 result;
        for (int i = 0; i < 4; i++) {
            result.m[i][i] = 1.0;
        }
        return result;
    }


};

#endif //RASTERIZER_MATRIX4_H
