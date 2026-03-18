#include <iostream>
#include <SDL3/SDL.h>
#include "renderer/framebuffer.h"
#include "renderer/draw.h"
#include "math/color.h"

// Window configuration constants
constexpr int SCREEN_WIDTH  = 1280;
constexpr int SCREEN_HEIGHT = 720;

constexpr int TARGET_FPS = 100;
constexpr float TARGET_FRAME_TIME = 1000.0f / TARGET_FPS;

void RenderTests(Framebuffer& framebuffer, float time);

int main(int argc, char* argv[]) {
   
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
		
		// Renderer Step 3: Render tests
		double time = static_cast<double>(frameStart) * 0.001f;
		RenderTests(framebuffer, (float)time);

		// Renderer Step 3: Upload CPU buffer to SDL texture
		SDL_UpdateTexture(texture, nullptr, framebuffer.pixels.data(), SCREEN_WIDTH * sizeof(uint32_t));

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
void DrawGradientTest(Framebuffer& framebuffer)
{
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            uint8_t r = x % 256;
            uint8_t g = y % 256;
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

void RenderTests(Framebuffer& framebuffer, float time)
{
    // Base background
    DrawGradientTest(framebuffer);

    // Optional tests (toggle as needed)
    DrawStaticTriangleTest(framebuffer);
    DrawRotatingTriangleTest(framebuffer, time);

    // Uncomment if needed:
    // DrawRandomLinesTest(framebuffer, lines);
}