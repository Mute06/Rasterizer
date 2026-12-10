#include "Projection.h"



Matrix4 OrthographicProjection(const ImagePlane &imagePlane) {
    Matrix4 M;

    double r = imagePlane.right;
    double l = imagePlane.left;
    double t = imagePlane.top;
    double b = imagePlane.bottom;
    double n = imagePlane.near;
    double f = imagePlane.far;

    M(0,0) = 2.0 / (r - l);
    M(1,1) = 2.0 / (t - b);
    M(2,2) = -2.0 / (f - n);
    M(0,3) = -(r + l) / (r - l);
    M(1,3) = -(t + b) / (t - b);
    M(2,3) = -(f + n) / (f - n);
    M(3,3) = 1.0;
    return M;
}

Matrix4 PerspectiveProjection(const ImagePlane &imagePlane) {
    Matrix4 M;

    double r = imagePlane.right;
    double l = imagePlane.left;
    double t = imagePlane.top;
    double b = imagePlane.bottom;
    double n = imagePlane.near;
    double f = imagePlane.far;

    M(0,0) = 2.0 * n / (r - l);
    M(0,2) = (r + l) / (r - l);
    M(1,1) = 2.0 * n / (t - b);
    M(1,2) = (t + b) / (t - b);

    M(2,2) = -(f + n) / (f - n);
    M(2,3) = -(2.0 * f * n) / (f - n);

    M(3,2) = -1.0;
    return M;
}
Matrix4 CalculateProjectionMatrix(const Camera &camera) {
    const ImagePlane& plane = camera.imagePlane;
    double l = plane.left;
    double r = plane.right;
    double b = plane.bottom;
    double t = plane.top;
    double n = plane.near;
    double f = plane.far;

    // Validate projection parameters
    if (r == l || t == b || f == n) {
        throw std::invalid_argument(
            "Invalid projection plane dimensions."
        );
    }

    if (n <= 0.0 || f <= n) {
        throw std::invalid_argument(
            "Invalid near/far plane distances."
        );
    }
    Matrix4 P;
    if (camera.type == ProjectionType::Orthographic) {
        P = OrthographicProjection(plane);
    }
    else if (camera.type == ProjectionType::Perspective) {
        P = PerspectiveProjection(plane);
    }
    return P;
}


