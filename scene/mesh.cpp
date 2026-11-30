#include "scene/mesh.h"

Mesh CreateCube() {
	Mesh cube;

	// 4 Front vertices and 4 Back vertices
	cube.vertices = {
		{-0.5f, -0.5f, 0.5f}, {-0.5f, 0.5f, 0.5f}, {0.5f, 0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f, 0.5f, -0.5f}, {0.5f, 0.5f, -0.5f}, {0.5f, -0.5f, -0.5f}};

	cube.triangles = {
		{0, 3, 1}, // Front (+Z)
		{1, 3, 2},
		{4, 5, 7}, // Back (-Z)
		{7, 5, 6},
		{1, 2, 5}, // Top (+Y)
		{5, 2, 6},
		{0, 4, 3}, // Bottom (-Y)
		{3, 4, 7},
		{3, 7, 2}, // Right (+X)
		{2, 7, 6},
		{0, 1, 4}, // Left (-X)
		{4, 1, 5}};
        
	return cube;
}