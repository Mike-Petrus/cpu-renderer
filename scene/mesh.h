#pragma once

#include "math/math_types.h"
#include <cstdint>
#include <vector>

struct Triangle {
    int i0;
    int i1;
    int i2;

    uint32_t color;
};

struct Mesh {
    std::vector<math::Vec3f> vertices;
    std::vector<Triangle> triangles;
};

Mesh CreateCube();