#pragma once

#include <algorithm>
#include <vector>
#include <cstdint>

struct Framebuffer {
    int width;                              // width in pixels
    int height;                             // height in pixels

    std::vector<uint32_t> pixels;           // linear array storing all pixel values
  
    Framebuffer(int w, int h) : width(w), height(h), pixels(w * h) {}

    void Clear(uint32_t color) {
        std::fill(pixels.begin(), pixels.end(), color);
    }

    void DrawPixel(int x, int y, uint32_t color) {
        if (x < 0 || x >= width || y < 0 || y >= height) {
            return;
        }

        pixels[y * width + x] = color;
    }

    // Pixel Format: 0xRRGGBBAA
};