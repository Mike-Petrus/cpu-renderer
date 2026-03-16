#include <iostream>
#include <SDL3/SDL.h>

// Window configuration constants
constexpr int WIDTH  = 1280;
constexpr int HEIGHT = 720;

constexpr int TARGET_FPS = 100;
constexpr float TARGET_FRAME_TIME = 1000.0f / TARGET_FPS;

int main(int argc, char* argv[]) {
   
	// Step 1: Initialize SDL
	// SDL_Init initializes the SDL library
	// SDL_INIT_VIDEO is required for creating windows and rendering.
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cerr << "SDL initialization failed: " << SDL_GetError() << std::endl;
		return -1;
	}

	// Step 2: Create the window
	// SDL_CreateWindow creates a window with the specified title and size.
	// SDL_WINDOW_RESIZABLE flag allows resizing if desired.
	SDL_Window* window = SDL_CreateWindow("CPU Renderer", WIDTH, HEIGHT, 0);

	if (!window) {
		std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
		SDL_Quit();
		return -1;
	}


	// Step 3: Main loop
	// The loop runs until the user closes the window.
	bool running = true;

	Uint64 previousTime = SDL_GetTicks();

	while (running) {
		Uint64 frameStart = SDL_GetTicks();

		// Step 4: Process events
		// SDL uses an event queue system for input and window events.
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

		// Step 5: Application update / rendering

		// Nothing yet — this is where our renderer will go later.

		// Frame Limiting
		Uint64 frameEnd = SDL_GetTicks();
		float frameTime = frameEnd - frameStart;

		if (frameTime < TARGET_FRAME_TIME) {
			SDL_Delay(TARGET_FRAME_TIME - frameTime);
		}
	}


	// Step 6: Cleanup

	// Destroy the window and shut down SDL before exiting.
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}