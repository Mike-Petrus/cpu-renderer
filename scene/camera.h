#pragma once

#include "math/math_types.h"

class Camera {
    public:
    
    math::Vec3f m_position;           // Camera m_position in World Space
    math::Vec3f m_target;             // Point the camera is looking at
    math::Vec3f m_upDirection;        // Up direction (usually {0, 1, 0})

    // Projection parameters
    float m_fov;
    float m_aspect;
    float m_nearPlane;
    float m_farPlane;

    Camera(math::Vec3f pos, math::Vec3f tar, math::Vec3f up, float fovRadians, float aspectRatio, float nearP, float farP)
    : m_position(pos), m_target(tar), m_upDirection(up), m_fov(fovRadians), m_aspect(aspectRatio), m_nearPlane(nearP), m_farPlane(farP)  {}

    math::Mat4f GetViewMatrix() const;                  // Returns camera's view matrix
    math::Mat4f GetPerspectiveMatrix() const;           // Returns cameras perspective matrix
};