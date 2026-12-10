#include "Renderer.h"

void Renderer::RenderScene(const Scene &scene) {
    for (const Camera& camera : scene.cameras) {
        width = camera.imagePlane.horRes;
        height = camera.imagePlane.verRes;

        colorBuffer = std::vector(width * height, scene.backgroundColor);
        depthBuffer = std::vector(width * height, std::numeric_limits<double>::infinity());

        viewportMatrix = CalculateViewportTransformation(width, height);
        Matrix4 viewMatrix = CalculateCameraTransformation(camera);
        Matrix4 projectionMatrix = CalculateProjectionMatrix(camera);



        for (const Instance& instance : scene.instances) {


            Matrix4 modelMatrix = CalculateModelMatrix(scene, instance);
            Matrix4 MV = viewMatrix * modelMatrix;

            const Mesh&  mesh = scene.meshes[instance.meshId - 1];

            for (const Triangle& triangle : mesh.triangles) {
                const Vertex& v0 = scene.vertices[triangle.vertexIds[0] - 1];
                const Vertex& v1 = scene.vertices[triangle.vertexIds[1] - 1];
                const Vertex& v2 = scene.vertices[triangle.vertexIds[2] - 1];

                //Transform to camera space
                Vec4 cam0 = MV * Vec4::Point(v0.position);
                Vec4 cam1 = MV * Vec4::Point(v1.position);
                Vec4 cam2 = MV * Vec4::Point(v2.position);

                //Back face Culling
                if (scene.cullingEnabled) {
                    if (IsBackFace(cam0.ToVec3(), cam1.ToVec3(), cam2.ToVec3(), camera.type)) {
                        continue;
                    }
                }

                Vec4 clip0 = projectionMatrix * cam0;
                Vec4 clip1 = projectionMatrix * cam1;
                Vec4 clip2 = projectionMatrix * cam2;

                if (instance.type == RenderingType::Wireframe) {
                    RenderWireframeTriangle(clip0, clip1, clip2, v0.color, v1.color, v2.color);
                }
                else if (instance.type == RenderingType::Solid) {
                    RenderSolidTriangle(clip0, clip1, clip2, v0.color, v1.color, v2.color);
                }

            }
        }


        WritePPM(camera.outputName, width, height, colorBuffer);
    }
}

void Renderer::SetPixel(int x, int y, double z, const Color &color) {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        return;
    }
    int idx = y * width + x;
    if (z < depthBuffer[idx]) {
        depthBuffer[idx] = z;
        colorBuffer[idx] = color;
    }
}

void Renderer::RenderWireframeTriangle(const Vec4 &p0, const Vec4 &p1, const Vec4 &p2, const Color &c0, const Color &c1,
    const Color &c2) {
    DrawLine(p0, p1, c0, c1);
    DrawLine(p1, p2, c1, c2);
    DrawLine(p2, p0, c2, c0);

}

void Renderer::DrawLine(Vec4 p0, Vec4 p1, Color c0, Color c1) {
    //Clip in 4D clip space
    if (!clipLine(p0, p1, c0, c1)) {
        return;
    }

    //Perspective divide
    Vec3 ndc0 = p0.ToVec3();
    Vec3 ndc1 = p1.ToVec3();

    //Viewport transform
    Vec3 s0 = (viewportMatrix * Vec4::Point(ndc0)).ToVec3();
    Vec3 s1 = (viewportMatrix * Vec4::Point(ndc1)).ToVec3();

    int x0 = static_cast<int>(std::round(s0.x));
    int y0 = static_cast<int>(std::round(s0.y));
    double z0 = s0.z;

    int x1 = static_cast<int>(std::round(s1.x));
    int y1 = static_cast<int>(std::round(s1.y));
    double z1 = s1.z;

    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);

    if (dx == 0 && dy == 0) {
        SetPixel(x0, y0, std::min(z0, z1), c0);
        return;
    }

    if (dx >= dy) {
        if (x0 > x1) {
            std::swap(x0, x1);
            std::swap(y0, y1);
            std::swap(z0, z1);
            std::swap(c0, c1);
        }

        int stepY = (y1 >= y0) ? 1 : -1;
        int d = 2 * dy - dx;
        int y = y0;

        for (int x = x0; x <= x1; x++) {
            double t = static_cast<double>(x - x0) / dx;
            double z = z0 + t * (z1 - z0);
            Color c{
                c0.r + t * (c1.r - c0.r),
                c0.g + t * (c1.g - c0.g),
                c0.b + t * (c1.b - c0.b)
            };
            SetPixel(x, y, z, c);

            if (d > 0) {
                y += stepY;
                d += 2 * (dy - dx);
            } else {
                d += 2 * dy;
            }
        }
    } else {
        if (y0 > y1) {
            std::swap(x0, x1);
            std::swap(y0, y1);
            std::swap(z0, z1);
            std::swap(c0, c1);
        }

        int stepX = (x1 >= x0) ? 1 : -1;
        int d = 2 * dx - dy;
        int x = x0;

        for (int y = y0; y <= y1; y++) {
            double t = static_cast<double>(y - y0) / dy;
            double z = z0 + t * (z1 - z0);
            Color c{
                c0.r + t * (c1.r - c0.r),
                c0.g + t * (c1.g - c0.g),
                c0.b + t * (c1.b - c0.b)
            };
            SetPixel(x, y, z, c);

            if (d > 0) {
                x += stepX;
                d += 2 * (dx - dy);
            } else {
                d += 2 * dx;
            }
        }
    }
}



bool Renderer::IsBackFace(const Vec3 &v0, const Vec3 &v1, const Vec3 &v2, ProjectionType projectionType) {
    Vec3 normal = Vec3::Cross(v1 - v0, v2 - v0);

    Vec3 viewDir = (projectionType == ProjectionType::Orthographic)
        ? Vec3(0.0, 0.0, -1.0)
        : (v0 + v1 + v2) / 3.0;

    // dot < 0 is front-facing, dot >= 0 is back-facing (cull)
    return Vec3::Dot(normal, viewDir) >= 0.0;
}

void Renderer::RenderSolidTriangle(const Vec4 &p0, const Vec4 &p1, const Vec4 &p2, const Color &c0, const Color &c1,
    const Color &c2) {

}


