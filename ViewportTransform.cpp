#include "ViewportTransform.h"

Matrix4 CalculateViewportTransformation(int width, int height) {
    Matrix4 V = Matrix4::Identity();

    V(0,0) = width / 2.0;
    V(0,3) = (width - 1) / 2.0;

    V(1,1) = height / 2.0;
    V(1,3) = (height - 1) / 2.0;

    V(2,2) = 0.5;
    V(2,3) = 0.5;

    return V;
}
