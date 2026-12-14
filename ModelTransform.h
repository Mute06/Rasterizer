#ifndef RASTERIZER_MODELTRANSFORM_H
#define RASTERIZER_MODELTRANSFORM_H

#include "matrix4.h"
#include "scene.h"
#include <cmath>
#include <numbers>

inline constexpr double pi = 3.14159265358979323846;

Matrix4 CalculateModelMatrix(const Scene& scene, const Instance& instance);
Matrix4 TranslationMatrix(const Translation& translation);
Matrix4 RotationMatrix(const Rotation& rotation);
Matrix4 ScaleMatrix(const Scaling &scale);

#endif //RASTERIZER_MODELTRANSFORM_H
