#pragma once

#include "math/math_types.h"

struct PointLight {
    math::Vec3f position;           // World Space position of Light
    math::Vec3f intensity;          // I: light intensity (diffuse & specular)
    math::Vec3f ambientIntensity;   // I_a: ambient light intensity
};