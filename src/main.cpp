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

	// Create some random lines
	// std::vector<std::vector<int>> lines(100);

	// for (int i = 0; i < 100; i++) {
	// 	int x0 = rand() % SCREEN_WIDTH;
	// 	int x1 = rand() % SCREEN_WIDTH;
	// 	int y0 = rand() % SCREEN_HEIGHT;
	// 	int y1 = rand() % SCREEN_HEIGHT;

	// 	lines[i].push_back(x0);
	// 	lines[i].push_back(y0);
	// 	lines[i].push_back(x1);
	// 	lines[i].push_back(y1);
	// }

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
		
		// Renderer Step 2: Color each pixel
		for (int y = 0; y < SCREEN_HEIGHT; y++) {
			for (int x = 0; x < SCREEN_WIDTH; x++) {
				uint8_t r = x % 256;
				uint8_t g = y % 256;
				uint8_t b = 128;

				uint32_t color = RGBA(r, g, b, 255);

				framebuffer.DrawPixel(x, y, color);
			}
		}

		// for (const auto& line : lines) {
		// 	gfx::DrawLine(framebuffer, line[0], line[1], line[2], line[3], RGBA(255, 255, 255, 255));
		// }

		// Test Triangle
		gfx::DrawTriangle(framebuffer, 200, 100, 400, 500, 800, 200, RGBA(255, 255, 255, 255));

		// Rotating Triangle
		float t = SDL_GetTicks() * 0.001f;

		int cx = SCREEN_WIDTH / 2;
		int cy = SCREEN_HEIGHT / 2;
		int size = 200;

		int x0 = cx + cos(t) * size;
		int y0 = cy + sin(t) * size;

		int x1 = cx + cos(t + 2.094f) * size;
		int y1 = cy + sin(t + 2.094f) * size;

		int x2 = cx + cos(t + 4.188f) * size;
		int y2 = cy + sin(t + 4.188f) * size;

		gfx::DrawTriangle(framebuffer, x0, y0, x1, y1, x2, y2, RGBA(255, 255, 255, 255));

		// Add blue fill after
		gfx::FillTriangle(framebuffer, x0, y0, x1, y1, x2, y2, RGBA(0, 0, 255, 255));

		// Renderer Step 3: Upload CPU buffer to SDL texture
		SDL_UpdateTexture(texture, nullptr, framebuffer.pixels.data(), SCREEN_WIDTH * sizeof(uint32_t));

		// Renderer Step 4: Present the texture to window
		SDL_RenderClear(renderer);
		SDL_RenderTexture(renderer, texture, nullptr, nullptr);
		SDL_RenderPresent(renderer);

		// Frame Limiting
		Uint64 frameEnd = SDL_GetTicks();
		float frameTime = frameEnd - frameStart;

		if (frameTime < TARGET_FRAME_TIME) {
			SDL_Delay(TARGET_FRAME_TIME - frameTime);
		}
	}

	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}