
#include "SceneParser.h"



using json = nlohmann::json;

// --------------------------------------------------
// Helper functions
// --------------------------------------------------

static Vec3 ParseVec3(const json& j) {
    if (!j.is_array() || j.size() != 3) {
        throw std::runtime_error(
            "Expected an array containing exactly 3 values."
        );
    }

    return Vec3(
        j[0].get<double>(),
        j[1].get<double>(),
        j[2].get<double>()
    );
}

static Color ParseColor(const json& j) {
    if (!j.is_array() || j.size() != 3) {
        throw std::runtime_error(
            "Expected a color array containing exactly 3 values."
        );
    }

    return Color{
        j[0].get<double>(),
        j[1].get<double>(),
        j[2].get<double>()
    };
}

static ProjectionType ParseProjectionType(const std::string& type) {
    if (type == "perspective")
        return ProjectionType::Perspective;

    if (type == "orthographic")
        return ProjectionType::Orthographic;

    throw std::runtime_error("Unknown camera projection type: " + type);
}

static RenderingType ParseRenderingType(const std::string& type) {
    if (type == "wireframe")
        return RenderingType::Wireframe;

    if (type == "solid")
        return RenderingType::Solid;

    throw std::runtime_error("Unknown rendering type: " + type);
}

static TransformationType ParseTransformationType(
    const std::string& type
) {
    if (type == "translation")
        return TransformationType::Translation;

    if (type == "scaling")
        return TransformationType::Scaling;

    if (type == "rotation")
        return TransformationType::Rotation;

    throw std::runtime_error(
        "Unknown transformation type: " + type
    );
}

// --------------------------------------------------
// Main parser
// --------------------------------------------------

Scene ParseScene(const std::string& filename) {

    // Open input file
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Could not open scene file: " + filename
        );
    }

    // Parse JSON directly from the stream
    json j = json::parse(file);

    Scene scene;

    // --------------------------------------------------
    // Background color and culling
    // --------------------------------------------------

    scene.backgroundColor = ParseColor(j.at("backgroundColor"));

    scene.cullingEnabled = j.at("culling_enabled").get<bool>();

    // --------------------------------------------------
    // Cameras
    // --------------------------------------------------

    for (const auto& cameraJson : j.at("cameras")) {

        Camera camera;

        camera.id = cameraJson.at("id").get<int>();

        camera.type = ParseProjectionType(
            cameraJson.at("type").get<std::string>()
        );

        camera.position = ParseVec3(
            cameraJson.at("position")
        );

        camera.gaze = ParseVec3(
            cameraJson.at("gaze")
        );

        camera.up = ParseVec3(
            cameraJson.at("up")
        );

        const auto& plane = cameraJson.at("imagePlane");

        camera.imagePlane.left =
            plane.at("left").get<double>();

        camera.imagePlane.right =
            plane.at("right").get<double>();

        camera.imagePlane.bottom =
            plane.at("bottom").get<double>();

        camera.imagePlane.top =
            plane.at("top").get<double>();

        camera.imagePlane.near =
            plane.at("near").get<double>();

        camera.imagePlane.far =
            plane.at("far").get<double>();

        camera.imagePlane.horRes =
            plane.at("horRes").get<int>();

        camera.imagePlane.verRes =
            plane.at("verRes").get<int>();

        camera.outputName =
            cameraJson.at("outputName").get<std::string>();

        scene.cameras.push_back(camera);
    }

    // --------------------------------------------------
    // Vertices
    // --------------------------------------------------

    for (const auto& vertexJson : j.at("vertices")) {

        Vertex vertex;

        vertex.id = vertexJson.at("id").get<int>();

        vertex.position = ParseVec3(
            vertexJson.at("position")
        );

        vertex.color = ParseColor(
            vertexJson.at("color")
        );

        scene.vertices.push_back(vertex);
    }

    // --------------------------------------------------
    // Translations
    // --------------------------------------------------

    for (const auto& translationJson : j.at("translations")) {

        Translation translation;

        translation.id = translationJson.at("id").get<int>();

        translation.value = ParseVec3(
            translationJson.at("value")
        );

        scene.translations.push_back(translation);
    }

    // --------------------------------------------------
    // Scalings
    // --------------------------------------------------

    for (const auto& scalingJson : j.at("scalings")) {

        Scaling scaling;

        scaling.id = scalingJson.at("id").get<int>();

        scaling.value = ParseVec3(
            scalingJson.at("value")
        );

        scene.scalings.push_back(scaling);
    }

    // --------------------------------------------------
    // Rotations
    // --------------------------------------------------

    for (const auto& rotationJson : j.at("rotations")) {

        Rotation rotation;

        rotation.id = rotationJson.at("id").get<int>();

        rotation.angle = rotationJson.at("angle").get<double>();

        rotation.axis = ParseVec3(
            rotationJson.at("axis")
        );

        scene.rotations.push_back(rotation);
    }

    // --------------------------------------------------
    // Meshes
    // --------------------------------------------------

    for (const auto& meshJson : j.at("meshes")) {

        Mesh mesh;

        mesh.id = meshJson.at("id").get<int>();

        for (const auto& triangleJson : meshJson.at("triangles")) {

            if (!triangleJson.is_array() || triangleJson.size() != 3) {
                throw std::runtime_error(
                    "A triangle must contain exactly 3 vertex IDs."
                );
            }

            Triangle triangle;

            triangle.vertexIds = {
                triangleJson[0].get<int>(),
                triangleJson[1].get<int>(),
                triangleJson[2].get<int>()
            };

            mesh.triangles.push_back(triangle);
        }

        scene.meshes.push_back(mesh);
    }

    // --------------------------------------------------
    // Instances
    // --------------------------------------------------

    for (const auto& instanceJson : j.at("instances")) {

        Instance instance;

        instance.id = instanceJson.at("id").get<int>();

        instance.meshId = instanceJson.at("meshId").get<int>();

        instance.type = ParseRenderingType(
            instanceJson.at("type").get<std::string>()
        );

        for (const auto& transformationJson :
             instanceJson.at("transformations")) {

            Transformation transformation;

            transformation.type = ParseTransformationType(
                transformationJson.at("type").get<std::string>()
            );

            transformation.id =
                transformationJson.at("id").get<int>();

            instance.transformations.push_back(transformation);
        }

        scene.instances.push_back(instance);
    }

    return scene;
}
