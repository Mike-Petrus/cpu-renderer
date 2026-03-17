#include <iostream>
#include <SDL3/SDL.h>
#include "renderer/framebuffer.h"
#include "math/color.h"

// Window configuration constants
constexpr int SCREEN_WIDTH  = 1280;
constexpr int SCREEN_HEIGHT = 720;

constexpr int TARGET_FPS = 100;
constexpr float TARGET_FRAME_TIME = 1000.0f / TARGET_FPS;

int main(int argc, char* argv[]) {
   
	// Step 1: Initialize SDL
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
		return -1;
	}

	// Step 2: Create the window
	SDL_Window* window = SDL_CreateWindow("CPU Renderer", SCREEN_WIDTH, SCREEN_HEIGHT, 0);

	if (!window) {
		std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
		SDL_Quit();

		return -1;
	}

	// Step 3: Create SDL Renderer
	SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

	if (!renderer) {
		std::cerr << "Failed to create renderer: " << SDL_GetError() << std::endl;
		SDL_DestroyWindow(window);
		SDL_Quit();

		return -1;
	}

	// Step 4: Create Streaming Texture
	// This texture will receiver our CPU framebuffer
	SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, SCREEN_WIDTH, SCREEN_HEIGHT);

	if (!texture) {
		std::cerr << "Failed to create texture: " << SDL_GetError() << std::endl;
	}

	// Step 5: Create CPU Framebuffer
	Framebuffer framebuffer(SCREEN_WIDTH, SCREEN_HEIGHT);

	// Step 6: Main loop
	bool running = true;

	while (running) {
		Uint64 frameStart = SDL_GetTicks();

		// Process events
		SDL_Event event;

		while (SDL_PollEvent(&event)) {
			switch (event.type) {
				// If the user closes the window, stop the loop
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

				// Note that we can write directly into the buffer instead of using DrawPixel()
				// to speed up drawing
				// e.g. direct indexing: framebuffer.pixels[y * framebuffer.width + x] = color;
				// this is how Clear() works

				// Or even faster with Row Pointer
				// for (int y = 0; y < SCREEN_HEIGHT; y++) {
				// 	uint32_t* row = &framebuffer.pixels[y * SCREEN_WIDTH];

				// 	for (int x = 0; x < SCREEN_WIDTH; x++) {
				// 		row[x] = 0xFF0000FF; // red
				// 	}
				// }
			}
		}

		// Animated Gradient
		// float time = frameStart * 0.001f;

		// for (int y = 0; y < SCREEN_HEIGHT; y++) {
		// 	for (int x = 0; x < SCREEN_WIDTH; x++) {
		// 		uint8_t r = (x + int(time * 100)) % 256;
		// 		uint8_t g = (y + int(time * 60)) % 256;
		// 		uint8_t b = 128;

		// 		framebuffer.DrawPixel(x, y, RGBA(r, g, b, 255));
		// 	}
		// }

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

	//////////////////////
	//     SUMMARY      //
	/////////////////////
	
	// Each Frame: Clear CPU framebuffer -> Upload pixels to SDL texture -> render texture to window

	// Step 6: Cleanup
	SDL_DestroyTexture(texture);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}