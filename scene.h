
#ifndef SCENE_H
#define SCENE_H

#include <array>
#include <string>
#include <vector>

#include "vec3.h"

struct Color {
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
};

enum class ProjectionType {
    Perspective,
    Orthographic
};

enum class RenderingType {
    Wireframe,
    Solid
};

enum class TransformationType {
    Translation,
    Scaling,
    Rotation
};

struct ImagePlane {
    double left;
    double right;
    double bottom;
    double top;
    double near;
    double far;

    int horRes;
    int verRes;
};

struct Camera {
    int id;
    ProjectionType type;

    Vec3 position;
    Vec3 gaze;
    Vec3 up;

    ImagePlane imagePlane;

    std::string outputName;
};

struct Vertex {
    int id;
    Vec3 position;
    Color color;
};

struct Translation {
    int id;
    Vec3 value;
};

struct Scaling {
    int id;
    Vec3 value;
};

struct Rotation {
    int id;
    double angle;
    Vec3 axis;
};

struct Triangle {
    std::array<int, 3> vertexIds;
};

struct Mesh {
    int id;
    std::vector<Triangle> triangles;
};

struct Transformation {
    TransformationType type;
    int id;
};

struct Instance {
    int id;
    int meshId;

    RenderingType type;

    // Order must be preserved!
    std::vector<Transformation> transformations;
};

struct Scene {
    Color backgroundColor;
    bool cullingEnabled;

    std::vector<Camera> cameras;
    std::vector<Vertex> vertices;

    std::vector<Translation> translations;
    std::vector<Scaling> scalings;
    std::vector<Rotation> rotations;

    std::vector<Mesh> meshes;
    std::vector<Instance> instances;
};

#endif // SCENE_H
