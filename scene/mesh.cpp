#include "scene/mesh.h"
#include "math/color.h"

Mesh CreateCube() {
	Mesh cube;

	const uint32_t red = RGBA(255, 0, 0, 255);
	const uint32_t green = RGBA(0, 255, 0, 255);
	const uint32_t blue = RGBA(0, 0, 255, 255);
	const uint32_t yellow = RGBA(255, 255, 0, 255);
	const uint32_t cyan = RGBA(0, 255, 255, 255);
	const uint32_t magenta = RGBA(255, 0, 255, 255);

	// 4 Front vertices and 4 Back vertices
	cube.vertices = {
		{-0.5f, -0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, -0.5f, -0.5f}};

	cube.triangles = {
		{0, 3, 1, red}, // Front (+Z)
		{1, 3, 2, red},
		{4, 5, 7, green}, // Back (-Z)
		{7, 5, 6, green},
		{1, 2, 5, blue}, // Top (+Y)
		{5, 2, 6, blue},
		{0, 4, 3, yellow}, // Bottom (-Y)
		{3, 4, 7, yellow},
		{3, 7, 2, cyan}, // Right (+X)
		{2, 7, 6, cyan},
		{0, 1, 4, magenta}, // Left (-X)
		{4, 1, 5, magenta}};
        

	return cube;
}