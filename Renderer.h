#ifndef RASTERIZER_RENDERER_H
#define RASTERIZER_RENDERER_H

#include <algorithm>
#include <vector>
#include <limits>

#include "scene.h"
#include "matrix4.h"
#include "PPMWriter.h"
#include "CameraTransform.h"
#include "Projection.h"
#include "ModelTransform.h"
#include "ViewportTransform.h"
#include "Clipping.h"


class Renderer {
public:
    void RenderScene(const Scene& scene);
private:
    int width = 0;
    int height = 0;

    std::vector<Color> colorBuffer;
    std::vector<double> depthBuffer;

    Matrix4 viewportMatrix;

    void SetPixel(int x, int y, double z, const Color& color);

    void RenderWireframeTriangle(const Vec4& p0, const Vec4& p1, const Vec4& p2,
                                const Color& c0, const Color& c1, const Color& c2);

    void DrawLine(Vec4 p0, Vec4 p1, Color c0, Color c1);

    bool IsBackFace(const Vec3& v0, const Vec3& v1, const Vec3& v2, ProjectionType projectionType);
    void RenderSolidTriangle(const Vec4& p0, const Vec4& p1, const Vec4& p2,
                                     const Color& c0, const Color& c1, const Color& c2);

};




#endif //RASTERIZER_RENDERER_H
