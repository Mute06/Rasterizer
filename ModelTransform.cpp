#include "ModelTransform.h"

//In the given order
Matrix4 CalculateModelMatrix(const Scene &scene, const Instance &instance) {
    Matrix4 modelMatrix = Matrix4::Identity();

    for (const Transformation& transform : instance.transformations) {
        Matrix4 current;
        if (transform.type == TransformationType::Translation) {
            Translation translation = scene.translations[transform.id - 1]; //Id's are given 1-indexed
            current =  TranslationMatrix(translation);
        }
        else if (transform.type == TransformationType::Rotation) {
            Rotation rotation = scene.rotations[transform.id - 1];
            current =  RotationMatrix(rotation);
        }
        else if (transform.type == TransformationType::Scaling) {
            Scaling scaling = scene.scalings[transform.id - 1];
            current = ScaleMatrix(scaling);
        }
        modelMatrix = current * modelMatrix;
    }
    return modelMatrix;
}

Matrix4 TranslationMatrix(const Translation &translation) {
    Matrix4 result = Matrix4::Identity();

    result(0,3) = translation.value.x;
    result(1,3) = translation.value.y;
    result(2,3) = translation.value.z;

    return result;
}

Matrix4 RotationMatrix(const Rotation &rotation) {
    double theta = rotation.angle * M_PI / 180.0;
    Vec3 u = rotation.axis.Normalize();

    double d = std::hypot(u.y, u.z);

    Matrix4 Rx;
    Matrix4 Ry;

    if (d < 1e-14) {

        // Axis is either +X or -X
        Rx = Matrix4::Identity();

        if (u.x > 0) {
            // +X -> +Z
            Ry = Matrix4::RotationY(Vec3(0, 0, 1));
        }
        else {
            // -X -> +Z
            Ry = Matrix4::RotationY(Vec3(0, 0, -1));
        }

    }
    else {
        Rx = Matrix4::RotationX(u);
        Ry = Matrix4::RotationY(u);
    }

    Matrix4 Rz = Matrix4::RotationZ(theta);

    Matrix4 R = Rx.Transpose() * Ry.Transpose() * Rz * Ry * Rx;

    return R;
}

Matrix4 ScaleMatrix(const Scaling &scale) {
    Matrix4 S;
    S(0,0) = scale.value.x;
    S(1,1) = scale.value.y;
    S(2,2) = scale.value.z;
    S(3,3) = 1.0;
    return S;
}


