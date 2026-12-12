#include "math/transform.h"
#include "renderer/depthbuffer.h"
#include "renderer/framebuffer.h"
#include "renderer/rasterizer.h"
#include "scene/camera.h"
#include "scene/mesh.h"
#include "scene/obj_loader.h"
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

// Camera constraints
constexpr float ORBIT_SENSITIVITY = 0.005f; // Radians per pixel dragged
constexpr float PAN_SENSITIVITY = 0.005f;	// World units per pixel dragged
constexpr float ZOOM_SENSITIVITY = 0.5f;	// World units per scroll tick
constexpr float KEY_PAN_SPEED = 3.0f;		// World units/sec for WASD

void RenderPhase9Scene(Framebuffer& fb, Depthbuffer& db, const Camera& camera, const Mesh& cube, const Mesh& testMesh, float time);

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

	// Test .obj exported from Maya
	std::optional<Mesh> loadedMesh = LoadMesh("assets/test_mine.obj");

	if (!loadedMesh) {
		std::cerr << "Failed to load assets/test_mine.obj\n";
		SDL_DestroyTexture(texture);
		SDL_DestroyRenderer(renderer);
		SDL_DestroyWindow(window);
		SDL_Quit();

		return -1;
	}

	const Mesh& testMesh = *loadedMesh;

	math::Vec3f camPos = {0.0f, 1.8f, 5.5f};

	Camera camera(
		camPos,
		{0.0f, 0.0f, 0.0f},
		{0.0f, 1.0f, 0.0f},
		70.0f * PI / 180.0f,
		static_cast<float>(SCREEN_WIDTH) / SCREEN_HEIGHT,
		0.1f,
		100.0f);

	bool running = true;

	Uint64 lastFrameTime = SDL_GetTicks();

	while (running) {
		Uint64 frameStart = SDL_GetTicks();
		float deltaTime = static_cast<float>(frameStart - lastFrameTime) * 0.001f;
		lastFrameTime = frameStart;

		SDL_Event event;

		while (SDL_PollEvent(&event)) {
			switch (event.type) {
			case SDL_EVENT_QUIT:
			case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
				running = false;
				break;

			case SDL_EVENT_KEY_DOWN:
				switch (event.key.key) {
				case SDLK_R:
					camera.Reset();
					break;
				case SDLK_ESCAPE:
					running = false;
					break;
				}
				break;

			case SDL_EVENT_MOUSE_MOTION:
				if (event.motion.state & SDL_BUTTON_LMASK) {
					// Mouse 1 drag: pan camera parallel to the screen plane
					camera.Pan(-event.motion.xrel * PAN_SENSITIVITY, event.motion.yrel * PAN_SENSITIVITY);
				}
				if (event.motion.state & SDL_BUTTON_RMASK) {
					// Mouse 2 drag: orbit camera around m_target
					camera.Orbit(-event.motion.xrel * ORBIT_SENSITIVITY, event.motion.yrel * ORBIT_SENSITIVITY);
				}
				break;

			case SDL_EVENT_MOUSE_WHEEL:
				// Scroll up (positive y) zooms closer by reducing m_distance
				camera.Zoom(-event.wheel.y * ZOOM_SENSITIVITY);
				break;
			}
		}

		// Poll continuously held WASD keys once per frame (scaled by deltaTime for FPS-independent speed)
		const bool* keys = SDL_GetKeyboardState(nullptr);
		float panRight = 0.0f;
		float panUp = 0.0f;

		if (keys[SDL_SCANCODE_W]) {
			panUp += KEY_PAN_SPEED * deltaTime;
		}
		if (keys[SDL_SCANCODE_S]) {
			panUp -= KEY_PAN_SPEED * deltaTime;
		}
		if (keys[SDL_SCANCODE_D]) {
			panRight += KEY_PAN_SPEED * deltaTime;
		}
		if (keys[SDL_SCANCODE_A]) {
			panRight -= KEY_PAN_SPEED * deltaTime;
		}

		if (panRight != 0.0f || panUp != 0.0f) {
			camera.Pan(panRight, panUp);
		}

		// Step 1: Clear both render targets before drawing the new frame
		// OpenGL-aligned NDC maps the far plane to +1.0f and the near plane to -1.0f,
		// so clearing the depth buffer to 1.0f ensures any visible fragment passes the first depth test
		framebuffer.Clear(0x1A1A2EFF);
		depthbuffer.Clear(1.0f);

		// Step 2: Rasterize the 3D scene into the CPU color and depth buffers
		float time = static_cast<float>(frameStart) * 0.001f;
		RenderPhase9Scene(framebuffer, depthbuffer, camera, cube, testMesh, time);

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
// Phase 9 Scene: Load .obj exported from Maya into Scene
//
// Replaces center canonical unit cube with mesh loaded by obj_loader
// and renders mesh with remaining cubes from Phase 8 (glossy red, matte teal,
// polished yellow, and satin blue). Uses 3 corner normals interpolated per-pixel
// for smoother Phong-shading:
// - Mouse 2 drag: Orbit around target
// - Mouse 1 drag / WASD: Pan parallel to screen plane
// - Scroll wheel: Zoom in/out
// - R: Reset camera to default view
// --------------------------------------------------
void RenderPhase9Scene(Framebuffer& fb, Depthbuffer& db, const Camera& camera, const Mesh& cube, const Mesh& testMesh, float time) {
	using namespace math;

	Mat4f view = camera.GetViewMatrix();
	Mat4f proj = camera.GetPerspectiveMatrix();
	const Vec3f& camPos = camera.GetPosition();

	// Elevated point light centered slightly right of origin for balanced 1/r^2 falloff across all 4 meshes
	PointLight light = {
		Vec3f{0.5f, 4.0f, 3.5f},
		Vec3f{25.0f, 25.0f, 25.0f},
		Vec3f{0.15f, 0.15f, 0.15f}};

	// Test Mesh (Center): Glossy red plastic spinning steadily at the world origin (default position doesn't need to be set)
	// Column-major transforms compose right-to-left: Scale -> RotateX -> RotateY
	Mat4f redModel = mul(RotateY(time * 0.9f), RotateX(time * 0.55f), Scale({1.2f, 1.2f, 1.2f}));
	Material redMaterial = {
		Vec3f{0.8f, 0.18f, 0.2f},
		Vec3f{0.8f, 0.18f, 0.2f},
		Vec3f{1.0f, 1.0f, 1.0f},
		64.0f};

	// Cube 2 (Orbiting): Matte teal cube orbiting and intersecting the center loaded mesh
	// to continuously demonstrate per-pixel Z-buffer occlusion
	Vec3f tealPos = {
		std::cos(time * 1.2f) * 1.15f,
		std::sin(time * 1.2f) * 0.4f,
		std::sin(time * 1.2f) * 1.15f};
	Mat4f tealRot = mul(RotateZ(time * 1.3f), RotateY(-time * 0.85f));
	Mat4f tealModel = mul(Translate(tealPos), tealRot, Scale({0.8f, 0.8f, 0.8f}));
	Material tealMaterial = {
		Vec3f{0.18f, 0.68f, 0.68f},
		Vec3f{0.18f, 0.68f, 0.68f},
		Vec3f{0.15f, 0.15f, 0.15f},
		6.0f};

	// Cube 3 (Left): Polished yellow with a tinted metallic specular highlight
	// and a slight vertical bob
	Vec3f yellowPos = {-2.25f, 0.35f + std::sin(time * 1.1f) * 0.25f, -0.4f};
	Mat4f yellowRot = mul(RotateY(-time * 0.75f), RotateZ(time * 0.5f));
	Mat4f yellowModel = mul(Translate(yellowPos), yellowRot, Scale({0.95f, 0.95f, 0.95f}));
	Material yellowMaterial = {
		Vec3f{0.85f, 0.65f, 0.15f},
		Vec3f{0.85f, 0.65f, 0.15f},
		Vec3f{1.0f, 0.85f, 0.4f},
		96.0f};

	// Cube 4 (Right): Blue cube with a broader, softer highlight
	Vec3f bluePos = {2.25f, -0.3f + std::cos(time * 0.95f) * 0.25f, 0.5f};
	Mat4f blueRot = mul(RotateX(time * 0.8f), RotateY(time * 0.65f));
	Mat4f blueModel = mul(Translate(bluePos), blueRot, Scale({0.95f, 0.95f, 0.95f}));
	Material blueMaterial = {
		Vec3f{0.2f, 0.38f, 0.85f},
		Vec3f{0.2f, 0.38f, 0.85f},
		Vec3f{0.6f, 0.75f, 1.0f},
		16.0f};

	// Render the loaded testMesh
	// Reuse the single canonical cube mesh across other three draw calls
	gfx::RenderMesh(fb, db, testMesh, redModel, view, proj, camPos, redMaterial, light);
	gfx::RenderMesh(fb, db, cube, tealModel, view, proj, camPos, tealMaterial, light);
	gfx::RenderMesh(fb, db, cube, yellowModel, view, proj, camPos, yellowMaterial, light);
	gfx::RenderMesh(fb, db, cube, blueModel, view, proj, camPos, blueMaterial, light);
}