#ifndef RASTERIZER_CLIPPING_H
#define RASTERIZER_CLIPPING_H
#include "vec4.h"
#include "scene.h"

bool visible(double den, double num, double &tEnter, double &tLeave);
bool clipLine(Vec4& p0, Vec4& p1, Color& c0, Color& c1);

#endif //RASTERIZER_CLIPPING_H
