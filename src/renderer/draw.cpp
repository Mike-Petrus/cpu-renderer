#pragma once
#include "draw.h"

void gfx::DrawPixel(Framebuffer& fb, int x0, int y0, uint32_t color) {
    fb.DrawPixel(x0, y0, color);
}

// Note: Bresenham is very efficient due to using only integer math and no floats
// However because GPUs can do many FLOPs in parallel and even modern CPUs
// that make use of pipelining and multiple cores can do more complex algorithms
// very efficiently
void gfx::DrawLine(Framebuffer& fb, int x0, int y0, int x1, int y1, uint32_t color) {

    // Delta x & y
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    // Direction to move in X/Y
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    // Error: difference in x and y progress
    // As we move 1 pixel in the x direction, we are off by 1 unit dy;
    int err = dx - dy;

    while (true) {
        // Draw the current pixel
        gfx::DrawPixel(fb, x0, y0, color);

        // Stop at the end of the line
        if (x0 == x1  && y0 == y1) {
            break;
        }

        // Double the error to avoid floats/fractions
        // e.g. err vs dx/2 or err vs dy/2
        int e2 = 2 * err;

        // If we haven't drifted too far horizontally
        // Move in X direction
        if (e2 > -dy) {

            err -= dy;      // moving in X reduces horizontal error
            x0 += sx;   // step x
        }
        // If we haven't drifted too far vertically
        // Move in Y direction
        if (e2 < dx) {

            err += dx;      // moving in Y reduces vertical error
            y0 += sy;   // step y
        }
    }

    // Each iteration
    // 1. Plot the current pixel
    // 2. Look at the error
    // 3. Ask   
    //          - Did we drift too far horiztontally?
    //          - Did we drift too far vertically?
    //
    // 4. Adjust position accordingly
}

void gfx::DrawTriangle(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {
    DrawLine(fb, x0, y0, x1, y1, color);
    DrawLine(fb, x1, y1, x2, y2, color);
    DrawLine(fb, x2, y2, x0, y0, color);
}

void gfx::FillFlatBottomTri(Framebuffer& fb, int x0, int y0, int x1, int y1, int x2, int y2, uint32_t color) {

    float invSlope1 = (float)(x1 - x0) / (y1 - y0);
    float invSlope2 = (float)(x2 - x0) / (y2 - y0);

    float curX1 = x0;
    float curX2 = x0;

    for (int y = y0; y <= y1; y++) {
        int xStart = (int)curX1;
        int xEnd = (int)curX2;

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

    float invSlope1 = (float)(x2 - x0) / (y2 - y0);
    float invSlope2 = (float)(x2 - x1) / (y2 - y1);

    float curx1 = x2;
    float curx2 = x2;

    for (int y = y2; y >= y0; y--) {
        int xStart = (int)curx1;
        int xEnd   = (int)curx2;

        if (xStart > xEnd) std::swap(xStart, xEnd);

        for (int x = xStart; x <= xEnd; x++) {
            gfx::DrawPixel(fb, x, y, color);
        }

        curx1 -= invSlope1;
        curx2 -= invSlope2;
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