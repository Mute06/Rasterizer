#ifndef RASTERIZER_PROJECTION_H
#define RASTERIZER_PROJECTION_H
#include "matrix4.h"
#include "scene.h"

Matrix4 OrthographicProjection(const ImagePlane& imagePlane);
Matrix4 PerspectiveProjection(const ImagePlane& imagePlane);
Matrix4 CalculateProjectionMatrix(const Camera& camera);

#endif //RASTERIZER_PROJECTION_H
