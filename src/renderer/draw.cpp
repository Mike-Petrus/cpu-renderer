#include <cmath>
#include <algorithm>
#include "draw.h"

void gfx::DrawPixel(Framebuffer& fb, int x0, int y0, uint32_t color) {
    fb.DrawPixel(x0, y0, color);
}

void gfx::DrawLine(Framebuffer& fb, int x0, int y0, int x1, int y1, uint32_t color) {

    // Delta x & y
    int dx = std::abs(x1 - x0);
    int dy = std::abs(y1 - y0);

    // Direction to move in X/Y
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    // Error: difference in x and y progress
    int err = dx - dy;

    while (true) {
        gfx::DrawPixel(fb, x0, y0, color);

        if (x0 == x1  && y0 == y1) {
            break;
        }

        int e2 = 2 * err;

        if (e2 > -dy) {

            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {

            err += dx;
            y0 += sy;
        }
    }
}

void gfx::DrawTriangle(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
    DrawLine(fb, x0, y0, x1, y1, color);
    DrawLine(fb, x1, y1, x2, y2, color);
    DrawLine(fb, x2, y2, x0, y0, color);
}

void gfx::FillFlatBottomTri(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
    // Safety
    if (y1 == y0 || y2 == y0) {
        return;
    }

    float invSlope1 = (float)(x1 - x0) / (y1 - y0);
    float invSlope2 = (float)(x2 - x0) / (y2 - y0);

    float curX1 = (float)x0;
    float curX2 = (float)x0;

    for (int y = y0; y <= y1; y++) {
        // ceil/floor aligns with raster rules (top-left fill convention)
        int xStart = (int)std::ceil(curX1);
        int xEnd = (int)std::floor(curX2);

        if (xStart > xEnd) {
            std::swap(xStart, xEnd);
        }

        for (int x = xStart; x <= xEnd; x++) {
            gfx::DrawPixel(fb, x, y, color);
        }

        curX1 += invSlope1;
        curX2 += invSlope2;
    }
}

void gfx::FillFlatTopTri(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
    // Safety
    if (y2 == y0 || y2 == y1) {
        return;
    }

    float invSlope1 = (float)(x2 - x0) / (y2 - y0);
    float invSlope2 = (float)(x2 - x1) / (y2 - y1);

    float curX1 = (float)x2;
    float curX2 = (float)x2;

    for (int y = y2; y >= y0; y--) {
        int xStart = (int)std::ceil(curX1);
        int xEnd   = (int)std::floor(curX2);

        if (xStart > xEnd) std::swap(xStart, xEnd);

        for (int x = xStart; x <= xEnd; x++) {
            gfx::DrawPixel(fb, x, y, color);
        }

        curX1 -= invSlope1;
        curX2 -= invSlope2;
    }
}

void gfx::FillTriangle(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {

    // Sort vertice by Y
    if (y0 > y1) { std::swap(y0, y1); std::swap(x0, x1); }
    if (y1 > y2) { std::swap(y1, y2); std::swap(x1, x2); }
    if (y0 > y1) { std::swap(y0, y1); std::swap(x0, x1); }

    if (y1 == y2) {
        FillFlatBottomTri(fb, x0, y0, x1, y1, x2, y2, color);
    }
    else if (y0 == y1) {
        FillFlatTopTri(fb, x0, y0, x1, y1, x2, y2, color);
    }
    else {
        // Split triangle
        int x3 = (int)(x0 + ((float)(y1 - y0) / (y2 - y0)) * (x2 - x0));
        int y3 = y1;

        FillFlatBottomTri(fb, x0, y0, x1, y1, x3, y3, color);
        FillFlatTopTri(fb, x1, y1, x3, y3, x2, y2, color);
    }
}