#pragma once

#include "math/math_types.h"
#include <vector>

struct Vertex {
	math::Vec3f position;
	math::Vec3f normal;
	math::Vec2f uv;
};

struct Triangle {
	int i0;
	int i1;
	int i2;
};

struct Mesh {
	std::vector<Vertex> vertices;
	std::vector<Triangle> triangles;
};

Mesh CreateCube();