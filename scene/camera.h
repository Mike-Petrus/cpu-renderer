#pragma once

#include "math/math_types.h"

class Camera {
  public:
	Camera(
		const math::Vec3f& position,
		const math::Vec3f& target,
		const math::Vec3f& upDirection,
		float fov,
		float aspect,
		float nearPlane,
		float farPlane);

	math::Mat4f GetViewMatrix() const;		  // Returns camera's view matrix
	math::Mat4f GetPerspectiveMatrix() const; // Returns camera's perspective matrix
	const math::Vec3f& GetPosition() const;

	void Orbit(float deltaYaw, float deltaPitch);
	void Pan(float deltaRight, float deltaUp);
	void Zoom(float deltaDistance);
	void Reset();

  private:
	void UpdatePosition();

	math::Vec3f m_position;	   // Camera position in World Space
	math::Vec3f m_target;	   // Point the camera is looking at
	math::Vec3f m_upDirection; // Up direction (usually {0, 1, 0})

	// Projection parameters
	float m_fov;
	float m_aspect;
	float m_nearPlane;
	float m_farPlane;

	// Spherical orbit coordinates around m_target (radians and world units)
	float m_yaw;
	float m_pitch;
	float m_distance;

	// Saved initial state for Reset()
	math::Vec3f m_defaultTarget;
	float m_defaultYaw;
	float m_defaultPitch;
	float m_defaultDistance;
};