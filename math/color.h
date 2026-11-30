#pragma once

#include "math/math_types.h"
#include <algorithm>
#include <cstdint>

// ------------------------------------------------------------
// RGBA Color Packing Utility
//
// Graphics APIs and framebuffers typically store colors as a
// single 32-bit integer instead of four separate values.
//
// Each color channel (Red, Green, Blue, Alpha) uses 8 bits,
// giving the format:
//
//    0xRRGGBBAA
//
// Byte layout in memory:
//
//    [ Red ][ Green ][ Blue ][ Alpha ]
//      8b      8b       8b       8b
//
// This matches the texture format used in our renderer:
//
//    SDL_PIXELFORMAT_RGBA8888
//
// Because the formats match exactly, we can copy our CPU
// framebuffer directly into the SDL texture without converting
// the color values.
// ------------------------------------------------------------

// ------------------------------------------------------------
// RGBA
//
// Packs four 8-bit color components into a single 32-bit pixel.
//
// Parameters:
//    r → red channel   (0–255)
//    g → green channel (0–255)
//    b → blue channel  (0–255)
//    a → alpha channel (0–255)
//
// Bit shifting moves each component into its correct position:
//
//    r << 24  → moves red into the highest byte
//    g << 16  → moves green into the next byte
//    b << 8   → moves blue into the third byte
//    a        → stays in the lowest byte
//
// The components are combined using bitwise OR (|).
//
// Example:
//
//    uint32_t red = RGBA(255, 0, 0, 255);
//
// Produces:
//
//    0xFF0000FF
// ------------------------------------------------------------
inline uint32_t RGBA(uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
	return (static_cast<uint32_t>(r) << 24) | (static_cast<uint32_t>(g) << 16) | (static_cast<uint32_t>(b) << 8) | static_cast<uint32_t>(a);
}

inline uint32_t Vec3ToRGBA(const math::Vec3f& color) {
	uint8_t r = static_cast<uint8_t>(std::clamp(color.x, 0.0f, 1.0f) * 255.0f);
	uint8_t g = static_cast<uint8_t>(std::clamp(color.y, 0.0f, 1.0f) * 255.0f);
	uint8_t b = static_cast<uint8_t>(std::clamp(color.z, 0.0f, 1.0f) * 255.0f);

	return RGBA(r, g, b, 255);
}