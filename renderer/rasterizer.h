#pragma once

#include "math/math_types.h"
#include "renderer/depthbuffer.h"
#include "renderer/framebuffer.h"
#include "scene/light.h"
#include "scene/material.h"
#include "scene/mesh.h"

namespace gfx {
	float EdgeFunction(const math::Vec3f& a, const math::Vec3f& b, const math::Vec3f& p);

	math::Vec3f ComputeBlinnPhong(
		const math::Vec3f& worldPos,
		const math::Vec3f& normal,
		const math::Vec3f& cameraPos,
		const Material& material,
		const PointLight& light);

	void DrawTriangle3D(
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
		const math::Vec3f& cameraPos);

	void RenderMesh(
		Framebuffer& fb,
		Depthbuffer& db,
		const Mesh& mesh,
		const math::Mat4f& model,
		const math::Mat4f& view,
		const math::Mat4f& projection,
		const math::Vec3f& cameraPos,
		const Material& material,
		const PointLight& light);
} // namespace gfx