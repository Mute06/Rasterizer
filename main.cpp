
#include <iostream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

#include "SceneParser.h"
#include "ModelTransform.h"
#include "CameraTransform.h"
#include "Projection.h"

using namespace std;

// --------------------------------------------------
// Helper: Print Vec3
// --------------------------------------------------

void PrintVec3(const string& label, const Vec3& v) {
    cout << left << setw(20) << label
         << "(" << v.x << ", "
         << v.y << ", "
         << v.z << ")\n";
}

// --------------------------------------------------
// Helper: Print Vec4
// --------------------------------------------------

void PrintVec4(const string& label, const Vec4& v) {
    cout << left << setw(20) << label
         << "(" << v.x << ", "
         << v.y << ", "
         << v.z << ", "
         << v.w << ")\n";
}

// --------------------------------------------------
// Test the complete transformation pipeline
// --------------------------------------------------

void TestPipeline(const Scene& scene) {

    cout << fixed << setprecision(6);

    for (const Camera& camera : scene.cameras) {

        cout << "\n========================================\n";
        cout << "CAMERA " << camera.id << "\n";
        cout << "========================================\n";

        // Calculate camera matrices
        Matrix4 V = CalculateCameraTransformation(camera);
        Matrix4 P = CalculateProjectionMatrix(camera);

        cout << "Projection type: "
             << (camera.type == ProjectionType::Perspective
                    ? "Perspective"
                    : "Orthographic")
             << "\n";

        for (const Instance& instance : scene.instances) {

            cout << "\n----------------------------------------\n";
            cout << "Instance: " << instance.id << "\n";
            cout << "Mesh: " << instance.meshId << "\n";
            cout << "----------------------------------------\n";

            // Calculate model matrix
            Matrix4 M = CalculateModelMatrix(scene, instance);

            // Get referenced mesh
            const Mesh& mesh =
                scene.meshes.at(instance.meshId - 1);

            if (mesh.triangles.empty()) {
                cout << "Mesh has no triangles.\n";
                continue;
            }

            // Test the first vertex of the first triangle
            const Triangle& triangle = mesh.triangles[0];

            int vertexId = triangle.vertexIds[0];

            const Vertex& vertex =
                scene.vertices.at(vertexId - 1);

            cout << "Testing vertex ID: " << vertex.id << "\n\n";

            // 1. Original local coordinates
            Vec4 local = Vec4::Point(vertex.position);

            // 2. Modeling transformation
            Vec4 world = M * local;

            // 3. Viewing transformation
            Vec4 cameraSpace = V * world;

            // 4. Projection transformation
            Vec4 clip = P * cameraSpace;

            PrintVec3("Local position", vertex.position);
            PrintVec4("World position", world);
            PrintVec4("Camera position", cameraSpace);
            PrintVec4("Clip coordinates", clip);

            if (abs(clip.w) < 1e-14) {
                cout << "WARNING: Clip w is approximately zero!\n";
                continue;
            }

            Vec3 ndc = clip.ToVec3();
            PrintVec3("NDC coordinates", ndc);
            // Check whether the projected point is inside NDC
            bool inside =
                ndc.x >= -1.0 && ndc.x <= 1.0 &&
                ndc.y >= -1.0 && ndc.y <= 1.0 &&
                ndc.z >= -1.0 && ndc.z <= 1.0;

            cout << "Inside NDC volume: "
                 << (inside ? "YES" : "NO") << "\n";
        }
    }
}

// --------------------------------------------------
// Main
// --------------------------------------------------

int main(int argc, char* argv[]) {

    if (argc != 2) {
        cerr << "Usage: rasterizer <input_file.json>\n";
        return 1;
    }

    try {

        // Parse input
        Scene scene = ParseScene(argv[1]);

        cout << "Scene loaded successfully!\n";
        cout << "Cameras: " << scene.cameras.size() << "\n";
        cout << "Vertices: " << scene.vertices.size() << "\n";
        cout << "Meshes: " << scene.meshes.size() << "\n";
        cout << "Instances: " << scene.instances.size() << "\n";

        // Test transformations
        TestPipeline(scene);

    }
    catch (const exception& e) {

        cerr << "\nERROR: " << e.what() << "\n";
        return 1;

    }

    return 0;
}
