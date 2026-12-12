#include "scene/obj_loader.h"
#include <cstddef>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {
	// Holds the 0-based indices parsed from a single face corner token (e.g., "12/4/7")
	// A value of -1 means that attribute was omitted in the .obj file
	struct FaceCorner {
		int posIndex = -1;
		int uvIndex = -1;
		int normalIndex = -1;
	};

	// Splits one face corner token ("v", "v/vt", "v//vn", or "v/vt/vn") on '/'
	// and converts each present 1-based .obj index into a 0-based C++ vector index
	FaceCorner ParseFaceToken(const std::string& token) {
		FaceCorner corner;
		std::istringstream ss(token);
		std::string part;

		// Pull up to three '/' separated chunks: position / uv / normal
		// If a chunk is missing (ex. "5//8"), !part.empty() skips it and leaves that index as -1;
		if (std::getline(ss, part, '/') && !part.empty()) {
			corner.posIndex = std::stoi(part) - 1;
		}
		if (std::getline(ss, part, '/') && !part.empty()) {
			corner.uvIndex = std::stoi(part) - 1;
		}
		if (std::getline(ss, part, '/') && !part.empty()) {
			corner.normalIndex = std::stoi(part) - 1;
		}

		return corner;
	}
} // namespace loader

std::optional<Mesh> LoadMesh(const std::string& filepath) {
	// Open the .obj file for reading; return std::nullopt if the path is invalid or missing
	std::ifstream file(filepath);
	if (!file.is_open()) {
		return std::nullopt;
	}

	std::string line;

	// Temporary pools for raw geometry attributes ("v", "vt", "vn" lines)
	// before face ("f") lines combine them into unified Vertex structs
	std::vector<math::Vec3f> positions;
	std::vector<math::Vec2f> uvs;
	std::vector<math::Vec3f> normals;
	Mesh mesh;

	// Read the file one text line at a time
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
		// Vertex UV line: "vt u v" (ignores optional 3rd coordinate)
		else if (prefix == "vt") {
			float u, v;

			if (iss >> u >> v) {
				uvs.push_back(math::Vec2f{u, v});
			}
		}
		// Vertex normal line: "vn nx ny nz"
		else if (prefix == "vn") {
			float nx, ny, nz;

			if (iss >> nx >> ny >> nz) {
				normals.push_back(math::Vec3f{nx, ny, nz});
			}
		} else if (prefix == "f") {
			// Face line: "f c0 c1 c2 ..." (may be a triangle, quad, or n-gon; corners use v/vt/vn syntax)
			std::vector<int> faceVertexIndices;
			std::string token;
			bool faceHasNormals = true;

			while (iss >> token) {
				FaceCorner corner = ParseFaceToken(token);

				// Position is required; skip malformed corners or out-of-range corners
				if (corner.posIndex < 0 || corner.posIndex >= static_cast<int>(positions.size())) {
					continue;
				}

				// Look up UV if present and in bounds, otherwise default to (0, 0)
				math::Vec2f uv{0.0f, 0.0f};
				if (corner.uvIndex >= 0 && corner.uvIndex < static_cast<int>(uvs.size())) {
					uv = uvs[corner.uvIndex];
				}

				// Look up normal if present and in bounds, otherwise mark for flat-normal fallback
				math::Vec3f normal{0.0f, 0.0f, 0.0f};
				if (corner.normalIndex >= 0 && corner.normalIndex < static_cast<int>(normals.size())) {
					normal = normals[corner.normalIndex];
				} else {
					faceHasNormals = false;
				}
				// Assemble the unified Vertex, append it to mesh.vertices, and record its slot for this face
				int vertexIndex = static_cast<int>(mesh.vertices.size());
				mesh.vertices.push_back(Vertex{positions[corner.posIndex], normal, uv});
				faceVertexIndices.push_back(vertexIndex);
			}

			// Fan-triangulate the face around corner 0: [0, 1, 2], [0, 2, 3], [0, 3, 4], ...
			// Checking (i + 1 < size) avoids unsigned std::size_t underflow if a face has < 3 vertices
			for (std::size_t i = 1; i + 1 < faceVertexIndices.size(); i++) {
				int i0 = faceVertexIndices[0];
				int i1 = faceVertexIndices[i];
				int i2 = faceVertexIndices[i + 1];

				// If the .obj omitted normals, compute a CCW flat face normal
				// so RenderMesh never normalizes a zero vector into NaN
				if (!faceHasNormals) {
					math::Vec3f e1 = mesh.vertices[i1].position - mesh.vertices[i0].position;
					math::Vec3f e2 = mesh.vertices[i2].position - mesh.vertices[i0].position;
					math::Vec3f n = cross(e1, e2);

					float len = length(n);
					math::Vec3f flatNormal = (len > 1e-6f) ? (n / len) : math::Vec3f{0.0f, 1.0f, 0.0f};

					mesh.vertices[i0].normal = flatNormal;
					mesh.vertices[i1].normal = flatNormal;
					mesh.vertices[i2].normal = flatNormal;
				}

				mesh.triangles.push_back(Triangle{i0, i1, i2});
			}
		}
		// Any other prefix (#, o, g, s, mtllib, usemtl) is ignored
	}

	// Reject empty files or files with no valid geometry
	if (mesh.triangles.empty()) {
		return std::nullopt;
	}

	return mesh;
}