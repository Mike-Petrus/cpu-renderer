#include "scene/obj_loader.h"
#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

std::optional<Mesh> LoadMesh(const std::string& filepath) {
	// Open the .obj file for reading; return std::nullopt if the path is invalid or missing
    std::ifstream file(filepath);
	if (!file.is_open()) {
		return std::nullopt;
	}

	std::string line;

    // Temporary pool of raw 3D vertex positions ("v" lines) before faces assemble final Vertex structs
	std::vector<math::Vec3f> positions;
	Mesh mesh;

    // Read the file one text line at a time.
	while (std::getline(file, line)) {
		// Wrap the line in a string stream so >> splits tokens on spaces/tabs automatically
		std::istringstream iss(line);
		std::string prefix;

        // Skip blank or whitespace-only lines
		if (!(iss >> prefix)) {
			continue;
		}

        // Vertex position line: "v x y z"
		if (prefix == "v") {
			float x, y, z;

			if (iss >> x >> y >> z) {
				positions.push_back(math::Vec3f{x, y, z});
			}
		}
		else if (prefix == "f") {
            // Face line: "f i0 i1 i2 ..." (may be a triangle, quad, or n-gon; corners may contain slashes)
			std::vector<int> faceVertexIndices;
			std::string token;

			while (iss >> token) {
                // Convert 1-based .obj index to 0-based C++ vector index
				// std::stoi stops at the first '/', so "12/4/7" still extracts position index 12
				int posIndex = std::stoi(token) - 1;

                // Ignore out-of-range indices so malformed faces cannot crash
				if (posIndex < 0 || posIndex >= static_cast<int>(positions.size())) {
					continue;
				}

                // Record the slot this new Vertex will occupy in mesh.vertices, then append it
				// Uses a temporary unit up-normal until Chunk 3 adds "vn" and "vt" parsing
				int vertexIndex = static_cast<int>(mesh.vertices.size());
				mesh.vertices.push_back(Vertex{positions[posIndex], {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f}});
				faceVertexIndices.push_back(vertexIndex);
			}

            // Fan-triangulate the face around corner 0: [0, 1, 2], [0, 2, 3], [0, 3, 4], ...
			// Checking (i + 1 < size) avoids unsigned std::size_t underflow if a face has < 3 vertices
			for (std::size_t i = 1; i + 1 < faceVertexIndices.size(); i++) {
				mesh.triangles.push_back(Triangle{
					faceVertexIndices[0],
					faceVertexIndices[i],
					faceVertexIndices[i + 1]});
			}
		}
        // Any other prefix (#, o, g, s, vt, vn, mtllib, usemtl) is ignored for now
	}

    // Reject empty files or files with no valid geometry
	if (mesh.triangles.empty()) {
		return std::nullopt;
	}

	return mesh;
}
