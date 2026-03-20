#pragma once

#include "math/math_types.h"

class Camera {
    public:
    
    math::Vec3f position;           // Camera position in World Space
    math::Vec3f target;             // Point the camera is looking at
    math::Vec3f upDirection;        // Up direction (usually {0, 1, 0})

    // Projection parameters
    float fov;
    float aspect;
    float nearPlane;
    float farPlane;

    Camera(math::Vec3f pos, math::Vec3f tar, math::Vec3f up, float fovRadians, float aspectRatio, float nearP, float farP)
    : position(pos), target(tar), upDirection(up), fov(fovRadians), aspect(aspectRatio), nearPlane(nearP), farPlane(farP)  {}

    math::Mat4f GetViewMatrix() const;                  // Returns camera's view matrix
    math::Mat4f GetPerspectiveMatrix() const;           // Returns cameras perspective matrix
};