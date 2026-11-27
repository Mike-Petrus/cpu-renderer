#pragma once

#include <algorithm>
#include <vector>
#include <cstdint>

class Framebuffer {
    public:
  
    Framebuffer(int w, int h) : m_width(w), m_height(h), m_pixels(w * h) {}

    void Clear(uint32_t color) {
        std::fill(m_pixels.begin(), m_pixels.end(), color);
    }

    void DrawPixel(int x, int y, uint32_t color) {
        if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
            return;
        }

        m_pixels[y * m_width + x] = color;
    }

    const uint32_t* Data() const { return m_pixels.data(); }
	int Width() const { return m_width; }
	int Height() const { return m_height; }

    private:

    int m_width;                              // width in pixels
    int m_height;                             // height in pixels

    std::vector<uint32_t> m_pixels;           // linear array storing all pixel values

    // Pixel Format: 0xRRGGBBAA
};