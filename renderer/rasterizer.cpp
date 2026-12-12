#include "renderer/rasterizer.h"
#include "math/color.h"
#include "math/math_utils.h"
#include "math/projection.h"
#include <algorithm>
#include <cmath>

// Computes the 2D signed cross product (p - a) x (b - a) in screen space (ignoring z)
// The sign tells us which side of the directed edge a -> b the point p lies on
// The magnitude equals twice the area of the triangle formed by a, b, and p
float gfx::EdgeFunction(const math::Vec3f& a, const math::Vec3f& b, const math::Vec3f& p) {
	return (p.x - a.x) * (b.y - a.y) - (p.y - a.y) * (b.x - a.x);
}

math::Vec3f gfx::ComputeBlinnPhong(
	const math::Vec3f& worldPos,
	const math::Vec3f& normal,
	const math::Vec3f& cameraPos,
	const Material& material,
	const PointLight& light) {

	math::Vec3f toLight = light.position - worldPos; // Vector from pixel's worldPos toward light source
	float r = math::Length(toLight);				 // Radius/Distance from Light: r = || P_light - P_pixel ||

	// Ambient Lighting: La = Ka (ambient color) * Ia (ambient intensity)
	math::Vec3f ambient = material.ambient * light.ambientIntensity;

	// Guard against light and mesh passing through the same point
	if (r <= 1e-6f) {
		return ambient;
	}

	math::Vec3f l = toLight / r;  // Light Direction: l = normalized vector towards light source
	float nDotl = dot(normal, l); // n dot l: used for Diffuse and Specular lighting

	math::Vec3f result = ambient;

	if (nDotl > 0.0f) {
		math::Vec3f Ir2 = (light.intensity / (r * r));	 // I / r^2 : Inv-Sqr light falloff used for Diffuse and Specular lighting
		math::Vec3f V = normalize(cameraPos - worldPos); // V: the view vector / unit vector from P_pixel to camera
		math::Vec3f H = normalize(l + V);				 // H: halfway vector bisecting l and V
		float nDotH = dot(normal, H);					 // n dot H: measures how closely surface aligns to reflect light into camera

		// Diffuse Lighting: Ld = Kd (diffuse color) * (I / r^2) * max(0, n . l)
		math::Vec3f diffuse = material.diffuse * Ir2 * std::max(0.0f, nDotl);

		// Specular Lighting: Ls = Ks (specular color) * (I / r^2) * max(0, n . H)^p
		math::Vec3f specular = material.specular * Ir2 * std::pow(std::max(0.0f, nDotH), material.shininess);

		result += diffuse + specular;
	}

	return result;
}

void gfx::DrawTriangle3D(
	Framebuffer& fb,
	Depthbuffer& db,
	const math::Vec3f& v0,
	const math::Vec3f& v1,
	const math::Vec3f& v2,
	const math::Vec3f& world0,
	const math::Vec3f& world1,
	const math::Vec3f& world2,
	const math::Vec3f& normal0,
	const math::Vec3f& normal1,
	const math::Vec3f& normal2,
	const Material& material,
	const PointLight& light,
	const math::Vec3f& cameraPos) {

	// Signed double-area of the full triangle
	// With 3D CCW winding mapped to a Y-down screen, front-facing triangles produce ATotal > 0
	float ATotal = gfx::EdgeFunction(v0, v1, v2);

	// Back-face culling and degenerate guard:
	// ATotal < 0 means the triangle faces away from the camera; ATotal == 0 means zero screen area
	if (ATotal <= 0.0f) {
		return;
	}

	// Compute the triangle's screen-space bounding box (AABB) and clamp it to the framebuffer
	// so we only test pixels that can actually lie inside the triangle and on screen
	int minX = static_cast<int>(std::floor(std::min({v0.x, v1.x, v2.x})));
	minX = std::max(0, minX);

	int maxX = static_cast<int>(std::ceil(std::max({v0.x, v1.x, v2.x})));
	maxX = std::min(fb.Width() - 1, maxX);

	int minY = static_cast<int>(std::floor(std::min({v0.y, v1.y, v2.y})));
	minY = std::max(0, minY);

	int maxY = static_cast<int>(std::ceil(std::max({v0.y, v1.y, v2.y})));
	maxY = std::min(fb.Height() - 1, maxY);

	// Walk row-by-row (y outer, x inner) for sequential, cache-friendly buffer access
	for (int y = minY; y <= maxY; y++) {
		for (int x = minX; x <= maxX; x++) {
			// Sample at the center of the current pixel
			math::Vec3f p = {static_cast<float>(x) + 0.5f, static_cast<float>(y) + 0.5f, 0.0f};

			// Evaluate edge functions against each opposite edge of the triangle
			float w0 = gfx::EdgeFunction(v1, v2, p); // Opposite v0
			float w1 = gfx::EdgeFunction(v2, v0, p); // Opposite v1
			float w2 = gfx::EdgeFunction(v0, v1, p); // Opposite v2

			// Because ATotal > 0, the pixel is inside (or on the boundary of) the triangle iff all weights >= 0
			// Using >= 0 instead of > 0 prevents 1-pixel cracks along shared edges between adjacent triangles
			if (w0 >= 0.0f && w1 >= 0.0f && w2 >= 0.0f) {
				// Normalize weights into barycentric coordinates (alpha + beta + gamma == 1)
				float alpha = w0 / ATotal;
				float beta = w1 / ATotal;
				float gamma = 1.0f - alpha - beta;

				// Interpolate NDC depth across the triangle (linear in screen space for OpenGL perspective z)
				float z = alpha * v0.z + beta * v1.z + gamma * v2.z;

				// Only draw the pixel if this fragment is closer than what is already in the depth buffer
				if (db.TestAndSet(x, y, z)) {
					// Multiply the 3 world vertices * barycentric weights to find pixel's World Position
					math::Vec3f worldPos = (alpha * world0) + (beta * world1) + (gamma * world2);
					math::Vec3f normal = normalize((alpha * normal0) + (beta * normal1) + (gamma * normal2));

					// Use Blinn-Phong to get the pixels shaded RGB color
					// Convert to uint32_t RGBA color
					math::Vec3f color = ComputeBlinnPhong(worldPos, normal, cameraPos, material, light);
					uint32_t packedColor = Vec3ToRGBA(color);

					fb.DrawPixel(x, y, packedColor);
				}
			}
		}
	}
}

void gfx::RenderMesh(
	Framebuffer& fb,
	Depthbuffer& db,
	const Mesh& mesh,
	const math::Mat4f& model,
	const math::Mat4f& view,
	const math::Mat4f& projection,
	const math::Vec3f& cameraPos,
	const Material& material,
	const PointLight& light) {
	// Instead of going directly from Model Space to Clip Space
	// Multiply Projection * View to use after finding world space
	math::Mat4f VP = mul(projection, view);

	// Precompute a normal matrix
	// inverse transpose keeps normals perpendicular even during non-uniform scaling
	math::Mat4f normalMatrix = transpose(inverse(model));

	for (const Triangle& t : mesh.triangles) {
		// Look up the triangle's three model-space vertices using its index triple
		const Vertex& v0 = mesh.vertices[t.i0];
		const Vertex& v1 = mesh.vertices[t.i1];
		const Vertex& v2 = mesh.vertices[t.i2];

		// Get their positions
		const math::Vec3f& p0 = v0.position;
		const math::Vec3f& p1 = v1.position;
		const math::Vec3f& p2 = v2.position;

		// Promote each 3D point to 4D homogeneous coordinates (w = 1.0f so translation applies)
		// and transform directly from Model Space into World Space
		math::Vec4f world0 = mul(model, math::Vec4f{p0.x, p0.y, p0.z, 1.0f});
		math::Vec4f world1 = mul(model, math::Vec4f{p1.x, p1.y, p1.z, 1.0f});
		math::Vec4f world2 = mul(model, math::Vec4f{p2.x, p2.y, p2.z, 1.0f});

		// Extract the 3D world positions
		math::Vec3f w0 = math::ToVec3f(world0);
		math::Vec3f w1 = math::ToVec3f(world1);
		math::Vec3f w2 = math::ToVec3f(world2);

		// Normals are already given by OBJ file
		// But they must be transformed from Model Space to World Space without shifting
		// Use w = 0.0f for normals. Normals are directions not positions
		math::Vec3f n0 = math::Normalize(math::ToVec3f(mul(normalMatrix, math::Vec4f{v0.normal.x, v0.normal.y, v0.normal.z, 0.0f})));
		math::Vec3f n1 = math::Normalize(math::ToVec3f(mul(normalMatrix, math::Vec4f{v1.normal.x, v1.normal.y, v1.normal.z, 0.0f})));
		math::Vec3f n2 = math::Normalize(math::ToVec3f(mul(normalMatrix, math::Vec4f{v2.normal.x, v2.normal.y, v2.normal.z, 0.0f})));

		// Multiply World Space coordinates * VP to get Clip Space
		math::Vec4f c0 = mul(VP, world0);
		math::Vec4f c1 = mul(VP, world1);
		math::Vec4f c2 = mul(VP, world2);

		// Temporary near-plane guard (full frustum clipping is deferred)
		// Since clip.w == -z_view, any vertex with w <= 0 lies at or behind the camera;
		// skipping the triangle avoids divide-by-zero asserts and inverted projections
		if (c0.w <= 1e-6f || c1.w <= 1e-6f || c2.w <= 1e-6f) {
			continue;
		}

		// Perspective divide (Clip Space -> NDC [-1, 1]^3): divides x, y, z by w
		// to apply perspective foreshortening and map depth into [-1 (near), +1 (far)]
		math::Vec3f ndc_0 = math::PerspectiveDivide(c0);
		math::Vec3f ndc_1 = math::PerspectiveDivide(c1);
		math::Vec3f ndc_2 = math::PerspectiveDivide(c2);

		// Map NDC x and y into Y-down screen pixel coordinates while preserving ndc.z for the depth buffer
		math::Vec3f screen_0 = math::NDCToScreen(ndc_0, fb.Width(), fb.Height());
		math::Vec3f screen_1 = math::NDCToScreen(ndc_1, fb.Width(), fb.Height());
		math::Vec3f screen_2 = math::NDCToScreen(ndc_2, fb.Width(), fb.Height());

		// Rasterize the projected triangle with back-face culling and depth testing
		gfx::DrawTriangle3D(fb, db, screen_0, screen_1, screen_2, w0, w1, w2, n0, n1, n2, material, light, cameraPos);
	}
}