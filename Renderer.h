#ifndef RASTERIZER_RENDERER_H
#define RASTERIZER_RENDERER_H
#include "scene.h"
#include "matrix4.h"

class Renderer {
public:
    void RenderScene(const Scene& scene);
private:
    void RenderWireframeTriangle(const Vec4& p0, const Vec4& p1, const Vec4& p2);


    bool IsBackFace(const Vec3& v0, const Vec3& v1, const Vec3& v2, ProjectionType projectionType);

};




#endif //RASTERIZER_RENDERER_H
