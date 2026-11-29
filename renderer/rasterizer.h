#pragma once

#include "math/math_types.h"
#include "renderer/depthbuffer.h"
#include "renderer/framebuffer.h"
#include "scene/mesh.h"
#include <cstdint>

namespace gfx {
	float EdgeFunction(const math::Vec3f& a, const math::Vec3f& b, const math::Vec3f& p);

	void DrawTriangle3D(
		Framebuffer& fb,
		Depthbuffer& db,
		const math::Vec3f& v0,
		const math::Vec3f& v1,
		const math::Vec3f& v2,
		uint32_t color);

	void RenderMesh(
		Framebuffer& fb,
		Depthbuffer& db,
		const Mesh& mesh,
		const math::Mat4f& model,
		const math::Mat4f& view,
		const math::Mat4f& projection);
} // namespace gfx