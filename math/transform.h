#pragma once

#include "math/math_types.h"
#include "math/math_utils.h"
#include <cmath>

namespace math {

    inline Mat4f Identity() {
    	return Mat4f{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}};
    }
    
    inline Mat4f Translate(const Vec3f &t) {
    	return Mat4f{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {t.x, t.y, t.z, 1}};
    }
    
    inline Mat4f Scale(const Vec3f &s) {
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
} // namespace math