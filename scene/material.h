#pragma once

#include "math/math_types.h"

struct Material {
    math::Vec3f ambient;    // k_a: ambient reflectivity/color (RGB in 0.0f - 1.0f)
    math::Vec3f diffuse;    // k_d: diffuse surface color (RGB in 0.0f - 1.0f)
    math::Vec3f specular;   // k_s: specular highlight tint/color (RGB in 0.0f - 1.0f)
    float shininess;        // p: specular exponent (cos alpha)^p (higher = tighter, glossier; increasing p narrows reflection)
};