#pragma once

#include "math/math_types.h"
#include <cassert>
#include <cmath>

namespace math {

    inline float Length(const Vec3f &v) {
    	return linalg::length(v);
    }
    
    inline Vec3f Normalize(const Vec3f &v) {
    	return linalg::normalize(v);
    }
    
    inline Vec4f ToVec4f(const Vec3f &v, float w = 1.0f) {
    	return Vec4f{v.x, v.y, v.z, w};
    }
    
    inline Vec3f ToVec3f(const Vec4f &v) {
    	return Vec3f{v.x, v.y, v.z};
    }
    
    inline Vec3f PerspectiveDivide(const Vec4f &v) {
    	assert(std::abs(v.w) > 1e-6f);
    	return Vec3f{v.x / v.w, v.y / v.w, v.z / v.w};
    }
} // namespace math