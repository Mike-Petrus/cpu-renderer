#pragma once
#include "draw.h"

void gfx::DrawPixel(Framebuffer& fb, int x0, int y0, uint32_t color) {
    fb.DrawPixel(x0, y0, color);
}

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