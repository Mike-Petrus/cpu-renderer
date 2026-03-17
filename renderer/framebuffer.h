#pragma once

#include <vector>
#include <cstdint>

// ------------------------------------------------------------
// Framebuffer
//
// A simple CPU-side framebuffer that stores a 2D grid of pixels.
// Each pixel is stored as a 32-bit unsigned integer.
//
// Memory Layout:
//
//   pixels = [row0 | row1 | row2 | ...]
//
// Each row contains "width" pixels.
//
// To access pixel (x, y):
//
//   index = y * width + x
//
// This structure allows us to treat the framebuffer as a 1D
// array while logically representing a 2D image.
//
// The framebuffer will later be uploaded to an SDL texture
// so it can be displayed in the window.
// ------------------------------------------------------------



struct Framebuffer {
    int width;                              // width of framebuffer in pixels
    int height;                             // height of framebuffer in pixels

    std::vector<uint32_t> pixels;           // linear array storing all pixel values
                                            // Total size = width * height

    // Creates a framebuffer with the given width and height and allocates memory for all pixels.        
    Framebuffer(int w, int h) : width(w), height(h), pixels(w * h) {}

    // Fills the entire buffer with a single color (e.g. framebuffer.Clear(0x000000FF) black)
    // Usually called once per frame before rendering new geometry
    void Clear(uint32_t color) {
        std::fill(pixels.begin(), pixels.end(), color);
    }

    // Writes a single pixel into the framebuffer
    // x: horizontal coordinate, y: vertical coordinate, color: 32-bit RGBA color
    void DrawPixel(int x, int y, uint32_t color) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return;
        }

        pixels[y * width + x] = color;
    }

    // Pixel Format: 0xRRGGBBAA

    // RR = Red, GG = Green, BB = Blue, AA = Alpha
    // 8 bits allocated for each

    // This matches the SDL texture format: SDL_PIXELFORMAT_RGBA8888
    // Later this will allow us to upload the framebuffer directly 
    // to the GPU without conversion

// ------------------------------------------------------------
// Why a Linear Framebuffer?
//
// The framebuffer is stored as a 1D array instead of a 2D array:
//
//   index = y * width + x
//
// Reasons:
//
// 1. Contiguous Memory
//    All pixels are stored in a single continuous block,
//    which improves cache performance and avoids fragmentation.
//
// 2. Performance
//    Sequential memory access is much faster, especially when
//    iterating over every pixel during rendering.
//
// 3. Compatibility with SDL / GPU APIs
//    APIs like SDL_UpdateTexture expect a flat memory buffer.
//    A linear array maps directly without conversion.
//
// 4. Matches Real Graphics Pipelines
//    Modern GPUs and graphics APIs (OpenGL, Vulkan, etc.)
//    all operate on linear buffers.
//
// Note:
// A 2D array is still stored linearly in memory, but a 1D array
// gives us more control and flexibility.
// ------------------------------------------------------------

};