#include "math/projection.h"
#include "scene/camera.h"

math::Mat4f Camera::GetViewMatrix() const {
    return math::LookAt(m_position, m_target, m_upDirection);
}

math::Mat4f Camera::GetPerspectiveMatrix() const {
    return math::Perspective(m_fov, m_aspect, m_nearPlane, m_farPlane);
}