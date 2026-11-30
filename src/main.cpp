#include "math/transform.h"
#include "renderer/depthbuffer.h"
#include "renderer/framebuffer.h"
#include "renderer/rasterizer.h"
#include "scene/camera.h"
#include "scene/mesh.h"
#include <SDL3/SDL.h>
#include <cmath>
#include <iostream>
#include <numbers>

constexpr float PI = std::numbers::pi_v<float>;

// Window configuration constants
constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 720;

constexpr int BYTES_PER_PIXEL = static_cast<int>(sizeof(uint32_t));

constexpr int TARGET_FPS = 100;
constexpr float TARGET_FRAME_TIME = 1000.0f / TARGET_FPS;

void RenderPhase7Scene(Framebuffer& fb, Depthbuffer& db, const Mesh& cube, float time);

int main() {

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
		return -1;
	}

	SDL_Window* window = SDL_CreateWindow("CPU Renderer", SCREEN_WIDTH, SCREEN_HEIGHT, 0);

	if (!window) {
		std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
		SDL_Quit();

		return -1;
	}

	SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

	if (!renderer) {
		std::cerr << "Failed to create renderer: " << SDL_GetError() << std::endl;
		SDL_DestroyWindow(window);
		SDL_Quit();

		return -1;
	}

	SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);

	if (!texture) {
		std::cerr << "Failed to create texture: " << SDL_GetError() << std::endl;
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();

		return -1;
	}

	// Allocate render targets and scene geometry once before the main loop
	// to avoid per-frame heap allocations.
	Framebuffer framebuffer(SCREEN_WIDTH, SCREEN_HEIGHT);
	Depthbuffer depthbuffer(SCREEN_WIDTH, SCREEN_HEIGHT);
	Mesh cube = CreateCube();

	bool running = true;

	while (running) {
		Uint64 frameStart = SDL_GetTicks();

		SDL_Event event;

		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_EVENT_QUIT:
			case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
				running = false;
				break;
			}
		}

		// Step 1: Clear both render targets before drawing the new frame
		// OpenGL-aligned NDC maps the far plane to +1.0f and the near plane to -1.0f,
		// so clearing the depth buffer to 1.0f ensures any visible fragment passes the first depth test
		framebuffer.Clear(0x1A1A2EFF);
		depthbuffer.Clear(1.0f);

		// Step 2: Rasterize the 3D scene into the CPU color and depth buffers
		float time = static_cast<float>(frameStart) * 0.001f;
		RenderPhase7Scene(framebuffer, depthbuffer, cube, time);

		// Step 3: Upload the finished CPU framebuffer to the streaming SDL texture
		SDL_UpdateTexture(texture, nullptr, framebuffer.Data(), SCREEN_WIDTH * BYTES_PER_PIXEL);

		// Renderer Step 4: Present the texture to window
		SDL_RenderClear(renderer);
		SDL_RenderTexture(renderer, texture, nullptr, nullptr);
		SDL_RenderPresent(renderer);

		// Frame Limiting
		Uint64 frameEnd = SDL_GetTicks();
		float frameTime = float(frameEnd - frameStart);
		float remaining = TARGET_FRAME_TIME - frameTime;

		if (remaining > 0.0f) {
			SDL_Delay((Uint32)remaining);
		}
	}

	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}

// --------------------------------------------------
// Phase 7 Scene: Per-Pixel Blinn-Phong Lighting
//
// Renders two instances of the canonical unit cube mesh with
// distinct Material properties (glossy red at the origin, softer
// matte teal orbiting and intersecting it), lit by a single
// World-Space PointLight, verifying:
// - Outward surface normals derived from CCW triangle edges in World Space
// - Per-pixel Blinn-Phong shading (ambient, Lambert diffuse with 1/r^2 falloff,
//   and Blinn-Phong specular highlights)
// - Decoupled geometry and surface appearance (one shared Mesh, two Materials)
// - Early depth rejection (lighting only runs on fragments passing the Z-buffer)
// --------------------------------------------------
void RenderPhase7Scene(Framebuffer& fb, Depthbuffer& db, const Mesh& cube, float time) {
	using namespace math;

	// Orbiting camera looking back at the world origin (exercises both rotation and translation in LookAt).
	// Radius 4.5f keeps both cubes safely in front of the near plane (0.1f) throughout their motion.
	float camRadius = 4.5f;
	Vec3f camPos = {
		std::sin(time * 0.4f) * camRadius,
		1.5f,
		std::cos(time * 0.4f) * camRadius};

	Camera camera(
		camPos,
		{0.0f, 0.0f, 0.0f},
		{0.0f, 1.0f, 0.0f},
		70.0f * PI / 180.0f,
		static_cast<float>(SCREEN_WIDTH) / SCREEN_HEIGHT,
		0.1f,
		100.0f);

	Mat4f view = camera.GetViewMatrix();
	Mat4f proj = camera.GetPerspectiveMatrix();

	PointLight light = {Vec3f{2.5f, 3.0f, 3.0f}, Vec3f{18.0f, 18.0f, 18.0f}, Vec3f{0.15f, 0.15f, 0.15f}};

	// Cube 1: Spinning at the world origin.
	// Column-major transforms compose right-to-left: Scale -> RotateX -> RotateY.
	Mat4f centerModel = mul(RotateY(time), RotateX(time * 0.6f), Scale({1.2f, 1.2f, 1.2f}));
	Material centerMaterial = {Vec3f{0.8f, 0.2f, 0.2f}, Vec3f{0.8f, 0.2f, 0.2f}, Vec3f{1.0f, 1.0f, 1.0f}, 32.0f};

	// Cube 2: Smaller cube orbiting and slicing through Cube 1.
	// Column-major transforms compose right-to-left: Scale -> Rotation -> Translate.
	Vec3f orbitPos = {
		std::cos(time * 1.3f) * 1.1f,
		std::sin(time * 1.3f) * 0.35f,
		std::sin(time * 1.3f) * 1.1f};

	Mat4f orbitRotation = mul(RotateZ(time * 1.4f), RotateY(-time * 0.9f));
	Mat4f orbitModel = mul(Translate(orbitPos), orbitRotation, Scale({0.85f, 0.85f, 0.85f}));
	Material orbitMaterial = {Vec3f{0.2f, 0.7f, 0.7f}, Vec3f{0.2f, 0.7f, 0.7f}, Vec3f{0.3f, 0.3f, 0.3f}, 8.0f};

	// Reuse the single cube mesh for both draw calls; only the model matrix changes.
	gfx::RenderMesh(fb, db, cube, centerModel, view, proj, camPos, centerMaterial, light);
	gfx::RenderMesh(fb, db, cube, orbitModel, view, proj, camPos, orbitMaterial, light);
}