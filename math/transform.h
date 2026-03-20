#pragma once

#include <cmath>
#include "math/math_types.h"
#include "math/math_utils.h"

namespace math {

    inline Mat4f Identity() {
        return Mat4f{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    }

    inline Mat4f Translate(const Vec3f& t) {
        return Mat4f{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {t.x, t.y, t.z, 1}};
    }

    inline Mat4f Scale(const Vec3f& s) {
        return Mat4f{{s.x, 0, 0, 0}, {0, s.y, 0, 0}, {0, 0, s.z, 0}, {0, 0, 0, 1}};
    }

    inline Mat4f RotateX(float radians) {
        float c = std::cos(radians);
        float s = std::sin(radians);

        return Mat4f{{1, 0, 0, 0}, {0, c, s, 0}, {0, -s, c, 0}, {0, 0, 0, 1}};
    }

    inline Mat4f RotateY(float radians) {
        float c = std::cos(radians);
        float s = std::sin(radians);

        return Mat4f{{c, 0, -s, 0}, {0, 1, 0, 0}, {s, 0, c, 0}, {0, 0, 0, 1}};
    }

    inline Mat4f RotateZ(float radians) {
        float c = std::cos(radians);
        float s = std::sin(radians);

        return Mat4f{{c, s, 0, 0}, {-s, c, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    }

    inline Mat4f LookAt(math::Vec3f position, math::Vec3f target, math::Vec3f up) {
    
        Vec3f zAxis = normalize(position - target);         // Camera forward (-Z) points backwards in OpenGL
        Vec3f xAxis = normalize(cross(up, zAxis));          // Right vector
        Vec3f yAxis = cross(zAxis, xAxis);                  // True up vector

        // Projects camera positon onto each axis
        // and makes camera the origin by negating it
        Vec3f translation = {-dot(xAxis, position), -dot(yAxis, position), -dot(zAxis, position)};

        return Mat4f{
            {xAxis.x, xAxis.y, xAxis.z, 0},
            {yAxis.x, yAxis.y, yAxis.z, 0},
            {zAxis.x, zAxis.y, zAxis.z, 0},
            {translation.x, translation.y, translation.z, 1}
        };
    }

    inline Mat4f Perspective(float fov, float aspect, float nearPlane, float farPlane) {
        float f = 1.0f / std::tan(fov * 0.5f);

        return Mat4f{
            {f / aspect, 0, 0, 0},
            {0, f, 0, 0},
            {0, 0, (farPlane + nearPlane) / (nearPlane - farPlane), -1},
            {0, 0, (2 * farPlane * nearPlane) / (nearPlane - farPlane), 0}
        };  
    }

    inline Vec3f NDCToScreen(const Vec3f& ndc, int width, int height) {
        float x = (ndc.x + 1.0f) * 0.5f * width;
        float y = (1.0f - ndc.y) * 0.5f * height; // flip Y
        float z = ndc.z; // keep for depth later

        return Vec3f{x, y, z};
    }

    inline Vec3f TransformToScreen(const Vec3f& v, const Mat4f& model, const Mat4f& view, const Mat4f& projection, int width, int height) {
        Vec4f world = mul(model, ToVec4f(v));
        Vec4f viewPos = mul(view, world);
        Vec4f clip = mul(projection, viewPos);

        Vec3f ndc = PerspectiveDivide(clip);

        return NDCToScreen(ndc, width, height);
    }
}