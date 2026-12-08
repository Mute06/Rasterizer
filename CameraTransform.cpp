#include "CameraTransform.h"

#include "ModelTransform.h"

Matrix4 CalculateCameraTransformation(const Camera &camera) {

    Matrix4 translation = Matrix4::Identity();
    translation(0,3) = -camera.position.x;
    translation(1,3) = -camera.position.y;
    translation(2,3) = -camera.position.z;


    Vec3 gaze = camera.gaze.Normalize();
    Vec3 u = Vec3::Cross(gaze, camera.up).Normalize();
    Vec3 v = Vec3::Cross(u, gaze).Normalize();
    Vec3 w = -gaze;


    Matrix4 rotation = Matrix4::Identity();
    rotation(0,0) = u.x;
    rotation(0,1) = u.y;
    rotation(0,2) = u.z;

    rotation(1,0) = v.x;
    rotation(1,1) = v.y;
    rotation(1,2) = v.z;

    rotation(2,0) = w.x;
    rotation(2,1) = w.y;
    rotation(2,2) = w.z;

    rotation(3,3) = 1.0;

    Matrix4 result = rotation * translation;
    return result;
}
