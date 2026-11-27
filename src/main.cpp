#include <iostream>
#include <array>
#include <numbers>
#include <SDL3/SDL.h>
#include "renderer/framebuffer.h"
#include "renderer/draw.h"
#include "math/color.h"
#include "math/projection.h"
#include "scene/camera.h"

constexpr float PI = std::numbers::pi_v<float>;

// Window configuration constants
constexpr int SCREEN_WIDTH  = 1280;
constexpr int SCREEN_HEIGHT = 720;

constexpr int TARGET_FPS = 100;
constexpr float TARGET_FRAME_TIME = 1000.0f / TARGET_FPS;

void RenderTests(Framebuffer& framebuffer, float time);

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

	Framebuffer framebuffer(SCREEN_WIDTH, SCREEN_HEIGHT);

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

		// Renderer Step 1: Clear the Framebuffer
		framebuffer.Clear(0x1A1A2EFF);
		
		// Renderer Step 2: Render tests
		float time = static_cast<float>(frameStart) * 0.001f;
		RenderTests(framebuffer, time);

		// Renderer Step 3: Upload CPU buffer to SDL texture
		SDL_UpdateTexture(texture, nullptr, framebuffer.Data(), SCREEN_WIDTH * sizeof(uint32_t));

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
// Test 1: Gradient background
// --------------------------------------------------
void DrawGradientTest(Framebuffer& framebuffer) {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            uint8_t r = static_cast<uint8_t>(x % 256);
            uint8_t g = static_cast<uint8_t>(y % 256);
            uint8_t b = 128;

            framebuffer.DrawPixel(x, y, RGBA(r, g, b, 255));
        }
    }
}

// --------------------------------------------------
// Test 2: Random lines
// --------------------------------------------------
void DrawRandomLinesTest(Framebuffer& framebuffer, const std::vector<std::vector<int>>& lines) {
    for (const auto& line : lines) {
        gfx::DrawLine(framebuffer, line[0], line[1], line[2], line[3], RGBA(255, 255, 255, 255));
    }
}

// --------------------------------------------------
// Test 3: Static triangle
// --------------------------------------------------
void DrawStaticTriangleTest(Framebuffer& framebuffer) {
    gfx::DrawTriangle(framebuffer,
        200, 100,
        400, 500,
        800, 200,
        RGBA(255, 255, 255, 255));
}

// --------------------------------------------------
// Test 4: Rotating + Filled Triangle
// --------------------------------------------------
void DrawRotatingTriangleTest(Framebuffer& framebuffer, float time) {
    int cx = SCREEN_WIDTH / 2;
    int cy = SCREEN_HEIGHT / 2;
    int size = 200;

    int x0 = (int)(cx + std::cos(time) * size);
    int y0 = (int)(cy + std::sin(time) * size);

    int x1 = (int)(cx + std::cos(time + 2.094f) * size);
    int y1 = (int)(cy + std::sin(time + 2.094f) * size);

    int x2 = (int)(cx + std::cos(time + 4.188f) * size);
    int y2 = (int)(cy + std::sin(time + 4.188f) * size);

    // Outline
    gfx::DrawTriangle(framebuffer, x0, y0, x1, y1, x2, y2, RGBA(255, 255, 255, 255));

    // Fill
    gfx::FillTriangle(framebuffer, x0, y0, x1, y1, x2, y2, RGBA(0, 0, 255, 255));
}

// --------------------------------------------------
// Test 5: Transform Pipeline (Rotation + Translation)
// --------------------------------------------------
void DrawTransformTriangleTest(Framebuffer& framebuffer, float time) {
	using namespace math;

	// Define triangle in model space (centered at origin)
	Vec3f v0 = {-50.0f, -50.0f, 0.0f};
	Vec3f v1 = { 50.0f, -50.0f, 0.0f};
	Vec3f v2 = {  0.0f,  50.0f, 0.0f};

	// Build model transform
	Mat4f model = mul(
		Translate({SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f, 0.0f}),
		RotateZ(time)
	);

	// Transform vertices
	Vec4f tv0 = mul(model, ToVec4f(v0));
	Vec4f tv1 = mul(model, ToVec4f(v1));
	Vec4f tv2 = mul(model, ToVec4f(v2));

	Vec3f p0 = ToVec3f(tv0);
	Vec3f p1 = ToVec3f(tv1);
	Vec3f p2 = ToVec3f(tv2);

	// Draw outline
	gfx::DrawTriangle(
		framebuffer,
		(int)p0.x, (int)p0.y,
		(int)p1.x, (int)p1.y,
		(int)p2.x, (int)p2.y,
		RGBA(255, 255, 255, 255)
	);

	// Fill
	gfx::FillTriangle(
		framebuffer,
		(int)p0.x, (int)p0.y,
		(int)p1.x, (int)p1.y,
		(int)p2.x, (int)p2.y,
		RGBA(255, 100, 100, 255)
	);
}

// --------------------------------------------------
// Test 6: Projection Pipeline
// --------------------------------------------------

void DrawProjectedTriangleTest(Framebuffer& fb, float time) {
    using namespace math;

    // Define triangle in MODEL SPACE
    Vec3f v0 = {-1.0f, -1.0f, 0.0f};
    Vec3f v1 = { 1.0f, -1.0f, 0.0f};
    Vec3f v2 = { 0.0f,  1.0f, 0.0f};

    // Model transform (rotate + move forward)
    Mat4f model = mul(
        Translate({0, 0, -3}),
        RotateY(time)
    );

    // Camera
    Camera camera(
        {0, 0, 0},
        {0, 0, -1},
        {0, 1, 0},
        70.0f * PI / 180.0f,
        (float)SCREEN_WIDTH / SCREEN_HEIGHT,
        0.1f,
        100.0f
    );

    Mat4f view = camera.GetViewMatrix();
    Mat4f proj = camera.GetPerspectiveMatrix();

    // Transform vertices
    Vec3f p0 = TransformToScreen(v0, model, view, proj, SCREEN_WIDTH, SCREEN_HEIGHT);
    Vec3f p1 = TransformToScreen(v1, model, view, proj, SCREEN_WIDTH, SCREEN_HEIGHT);
    Vec3f p2 = TransformToScreen(v2, model, view, proj, SCREEN_WIDTH, SCREEN_HEIGHT);

    // Draw
    gfx::DrawTriangle(fb,
        (int)p0.x, (int)p0.y,
        (int)p1.x, (int)p1.y,
        (int)p2.x, (int)p2.y,
        RGBA(255, 255, 255, 255)
    );
}

// --------------------------------------------------
// Test 7: Wireframe Cube (Full 3D Pipeline)
// --------------------------------------------------
void DrawWireframeCubeTest(Framebuffer& fb, float time) {
    using namespace math;

    // Cube vertices (Model Space)
    constexpr std::array<Vec3f, 8> vertices = {{
        {-1, -1, -1}, { 1, -1, -1},
        { 1,  1, -1}, {-1,  1, -1},
        {-1, -1,  1}, { 1, -1,  1},
        { 1,  1,  1}, {-1,  1,  1}
    }};


    // Cube edges (index pairs)
    const int edges[][2] = {
        {0,1},{1,2},{2,3},{3,0}, // back face
        {4,5},{5,6},{6,7},{7,4}, // front face
        {0,4},{1,5},{2,6},{3,7}  // connections
    };

    // Model transform
    // Rotate + push cube forward
    Mat4f model = mul(
        Translate({0, 0, -5}),
        mul(RotateY(time), RotateX(time * 0.5f))
    );

    // Camera
    Camera camera(
        {0, 0, 0},     // position
        {0, 0, -1},    // looking down -Z
        {0, 1, 0},     // up
        70.0f * PI / 180.0f,
        (float)SCREEN_WIDTH / SCREEN_HEIGHT,
        0.1f,
        100.0f
    );

    Mat4f view = camera.GetViewMatrix();
    Mat4f proj = camera.GetPerspectiveMatrix();

    // Transform all vertices once
    std::array<Vec3f, vertices.size()> projected;

    for (size_t i = 0; i < vertices.size(); i++) {
        projected[i] = TransformToScreen(
            vertices[i],
            model,
            view,
            proj,
            SCREEN_WIDTH,
            SCREEN_HEIGHT
        );
    }

    // Draw edges
    for (const auto& edge : edges) {
        const Vec3f& p0 = projected[edge[0]];
        const Vec3f& p1 = projected[edge[1]];

        gfx::DrawLine(
            fb,
            (int)p0.x, (int)p0.y,
            (int)p1.x, (int)p1.y,
            RGBA(255, 255, 255, 255)
        );
    }
}

void RenderTests(Framebuffer& framebuffer, float time) {
	// ---------------------------------------
	// Background (always on)
	// ---------------------------------------
	DrawGradientTest(framebuffer);

	// ---------------------------------------
	// Phase 3 Tests (Rasterization)
	// ---------------------------------------
	// DrawStaticTriangleTest(framebuffer);
	// DrawRotatingTriangleTest(framebuffer, time);

	// ---------------------------------------
	// Phase 4 Test (Transforms)
	// ---------------------------------------
	// DrawTransformTriangleTest(framebuffer, time);

	// ---------------------------------------
	// Phase 5 Test (Projection)
	// ---------------------------------------
	//DrawProjectedTriangleTest(framebuffer, time);
	DrawWireframeCubeTest(framebuffer, time);

	// ---------------------------------------
	// Optional Debug Tests
	// ---------------------------------------
	// DrawRandomLinesTest(framebuffer, lines);
}