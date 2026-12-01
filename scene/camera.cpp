#include "scene/camera.h"
#include "math/math_utils.h"
#include "math/projection.h"

#include <algorithm>
#include <cmath>
#include <numbers>

Camera::Camera(
	const math::Vec3f& position,
	const math::Vec3f& target,
	const math::Vec3f& upDirection,
	float fov,
	float aspect,
	float nearPlane,
	float farPlane)
	: m_position(position),
	  m_target(target),
	  m_upDirection(upDirection),
	  m_fov(fov),
	  m_aspect(aspect),
	  m_nearPlane(nearPlane),
	  m_farPlane(farPlane),
	  m_yaw(0.0f),
	  m_pitch(0.0f),
	  m_distance(1.0f),
	  m_defaultTarget(target),
	  m_defaultYaw(0.0f),
	  m_defaultPitch(0.0f),
	  m_defaultDistance(1.0f) {

	// Convert the initial Cartesian offset (position - target) into spherical coordinates
	// so Orbit, Pan, Zoom, and Reset all operate on one consistent representation
	math::Vec3f offset = m_position - m_target;
	m_distance = math::Length(offset);

	// Guard against a degenerate camera sitting directly on top of its target
	if (m_distance <= 1e-6f) {

		m_distance = 1.0f;
		m_yaw = 0.0f;
		m_pitch = 0.0f;
	} 
	else {
		// Clamp y / distance to [-1, 1] so floating-point rounding never feeds NaN into std::asin
		m_pitch = std::asin(std::clamp(offset.y / m_distance, -1.0f, 1.0f));

		// atan2(x, z) matches UpdatePosition's x = sin(yaw), z = cos(yaw) convention
		m_yaw = std::atan2(offset.x, offset.z);
	}

	// Save initial orbit state so Reset() can snap back to the starting view
	m_defaultTarget = m_target;
	m_defaultYaw = m_yaw;
	m_defaultPitch = m_pitch;
	m_defaultDistance = m_distance;

	UpdatePosition();
}

math::Mat4f Camera::GetViewMatrix() const {
	return math::LookAt(m_position, m_target, m_upDirection);
}

math::Mat4f Camera::GetPerspectiveMatrix() const {
	return math::Perspective(m_fov, m_aspect, m_nearPlane, m_farPlane);
}

const math::Vec3f& Camera::GetPosition() const {
	return m_position;
}

void Camera::Orbit(float deltaYaw, float deltaPitch) {
	constexpr float maxPitch = 89.0f * std::numbers::pi_v<float> / 180.0f;

	m_yaw += deltaYaw;
	// Clamp pitch 1 degree shy of +/-90 degrees so the view vector never becomes
	// collinear with m_upDirection (which would cause a zero cross product in LookAt)
	m_pitch = std::clamp(m_pitch + deltaPitch, -maxPitch, maxPitch);

	UpdatePosition();
}

void Camera::Pan(float deltaRight, float deltaUp) {
	// Rebuild the camera's local orthonormal basis (same axes used by math::LookAt)
	// so panning always slides parallel to the current screen plane
	math::Vec3f zAxis = normalize(m_position - m_target);		// Backward (target -> camera)
	math::Vec3f xAxis = normalize(cross(m_upDirection, zAxis)); // Camera local right
	math::Vec3f yAxis = cross(zAxis, xAxis);					// Camera true local up

	// Shift the target along the screen plane; UpdatePosition() moves m_position
	// by the exact same offset automatically while keeping yaw, pitch, and distance intact
	m_target += xAxis * deltaRight + yAxis * deltaUp;

	UpdatePosition();
}

void Camera::Zoom(float deltaDistance) {
	// Keep distance safely above 0 (cannot cross through the target and invert)
	// and well inside the far clipping plane
	m_distance = std::clamp(m_distance + deltaDistance, 1.0f, 50.0f);

	UpdatePosition();
}

void Camera::Reset() {
	m_target = m_defaultTarget;
	m_yaw = m_defaultYaw;
	m_pitch = m_defaultPitch;
	m_distance = m_defaultDistance;

	UpdatePosition();
}

void Camera::UpdatePosition() {
	// Convert spherical coordinates (m_distance, m_yaw, m_pitch) back into a 3D offset:
	// pitch tilts vertically off the XZ plane, shrinking the horizontal radius by cos(pitch)
	float y = m_distance * std::sin(m_pitch);
	float rFloor = m_distance * std::cos(m_pitch);
	float x = rFloor * std::sin(m_yaw);
	float z = rFloor * std::cos(m_yaw);

	m_position = m_target + math::Vec3f{x, y, z};
}