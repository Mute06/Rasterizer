#include "Renderer.h"

void Renderer::RenderScene(const Scene &scene) {
    for (const Camera& camera : scene.cameras) {
        
    }
}

void Renderer::RenderWireframeTriangle(const Vec4 &p0, const Vec4 &p1, const Vec4 &p2) {

}

bool Renderer::IsBackFace(const Vec3 &v0, const Vec3 &v1, const Vec3 &v2, ProjectionType projectionType) {
    Vec3 normal = Vec3::Cross(v1 - v0, v2 - v0);

    Vec3 viewDir = (projectionType == ProjectionType::Orthographic)
        ? Vec3(0.0, 0.0, -1.0)
        : (v0 + v1 + v2) / 3.0;

    // dot < 0 is front-facing, dot >= 0 is back-facing (cull)
    return Vec3::Dot(normal, viewDir) >= 0.0;
}


