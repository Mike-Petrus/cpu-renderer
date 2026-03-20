#pragma once

#include "math/projection.h"
#include "math/camera.h"

math::Mat4f Camera::GetViewMatrix() const {
    return math::LookAt(position, target, upDirection);
}

math::Mat4f Camera::GetPerspectiveMatrix() const {
    return math::Perspective(fov, aspect, nearPlane, farPlane);
}