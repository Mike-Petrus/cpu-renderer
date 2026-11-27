#pragma once

#include "math/transform.h"

namespace math {

    // Builds a View Matrix that transforms world-space coordinates into camera-space.
    //
    // The camera is defined by:
    // - m_position: where the camera is located
    // - m_target:   what the camera is looking at
    // - up:       the world "up" direction
    //
    // This constructs an orthonormal basis:
    // - zAxis = camera forward direction (points backward in OpenGL: m_position - m_target)
    // - xAxis = camera right vector
    // - yAxis = camera true up vector
    //
    // The translation moves the world so that the camera becomes the origin.
    inline Mat4f LookAt(math::Vec3f m_position, math::Vec3f m_target, math::Vec3f up) {
    
        Vec3f zAxis = normalize(m_position - m_target);         // Camera forward (-Z) points backwards in OpenGL
        Vec3f xAxis = normalize(cross(up, zAxis));          // Right vector
        Vec3f yAxis = cross(zAxis, xAxis);                  // True up vector

        // Projects camera positon onto each axis
        // and makes camera the origin by negating it
        Vec3f translation = {-dot(xAxis, m_position), -dot(yAxis, m_position), -dot(zAxis, m_position)};

        return Mat4f{
            {xAxis.x, yAxis.x, zAxis.x, 0.0f},
            {xAxis.y, yAxis.y, zAxis.y, 0.0f},
            {xAxis.z, yAxis.z, zAxis.z, 0.0f},
            {translation.x, translation.y, translation.z, 1.0f}
        };
    }

    // Builds a Perspective Projection Matrix.
    //
    // Transforms view-space coordinates into clip-space, applying perspective foreshortening.
    // Objects farther from the camera appear smaller after the perspective divide.
    //
    // Parameters:
    // - m_fov: vertical field of view (in radians)
    // - m_aspect: width / height of the viewport
    // - m_nearPlane, m_farPlane: depth clipping range
    //
    // After this transform, coordinates must undergo perspective divide (divide by w)
    // to reach Normalized Device Coordinates (NDC).
    inline Mat4f Perspective(float m_fov, float m_aspect, float m_nearPlane, float m_farPlane) {
        float f = 1.0f / std::tan(m_fov * 0.5f);

        return Mat4f{
            {f / m_aspect, 0, 0, 0},
            {0, f, 0, 0},
            {0, 0, (m_farPlane + m_nearPlane) / (m_nearPlane - m_farPlane), -1},
            {0, 0, (2 * m_farPlane * m_nearPlane) / (m_nearPlane - m_farPlane), 0}
        };  
    }

    // Converts Normalized Device Coordinates (NDC) to screen-space pixel coordinates.
    //
    // Input range (after perspective divide):
    // - x, y ∈ [-1, 1]
    // - z ∈ [-1, 1] (kept for depth buffering)
    //
    // Output:
    // - x ∈ [0, width]
    // - y ∈ [0, height] (Y is flipped because screen space has origin at top-left)
    //
    // This is the final step before rasterization.
    inline Vec3f NDCToScreen(const Vec3f& ndc, int width, int height) {
        float x = (ndc.x + 1.0f) * 0.5f * width;
        float y = (1.0f - ndc.y) * 0.5f * height; // flip Y
        float z = ndc.z; // keep for depth later

        return Vec3f{x, y, z};
    }

    // Transforms a 3D point from Model Space all the way to Screen Space.
    //
    // Pipeline:
    // Model → World → View → Clip → NDC → Screen
    //
    // Steps:
    // 1. Apply model transform (object → world space)
    // 2. Apply view transform (world → camera space)
    // 3. Apply projection transform (camera → clip space)
    // 4. Perform perspective divide (clip → NDC)
    // 5. Convert NDC → screen coordinates
    //
    // This encapsulates the full vertex transformation pipeline.
    inline Vec3f TransformToScreen(const Vec3f& v, const Mat4f& model, const Mat4f& view, const Mat4f& projection, int width, int height) {
        Vec4f world = mul(model, ToVec4f(v));
        Vec4f viewPos = mul(view, world);
        Vec4f clip = mul(projection, viewPos);

        Vec3f ndc = PerspectiveDivide(clip);

        return NDCToScreen(ndc, width, height);
    }
}