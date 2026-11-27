#pragma once
#include <cstdint>
#include "renderer/framebuffer.h"

namespace gfx {
    void DrawPixel(Framebuffer& fb, int x, int y, uint32_t color);

    void DrawLine(Framebuffer& fb, int x0, int y0, int x1, int y1, uint32_t color);
    void DrawTriangle(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);

    void FillFlatBottomTri(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);
    void FillFlatTopTri(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);
    void FillTriangle(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color);
}