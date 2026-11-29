#pragma once

#include <algorithm>
#include <vector>

class Depthbuffer {
  public:
	Depthbuffer(int w, int h) : m_width(w), m_height(h), m_depth(w * h, 1.0f) {}

	void Clear(float value = 1.0f) {
		std::fill(m_depth.begin(), m_depth.end(), value);
	}

	// If the new depth value z < current depth(x,y), the new
	// fragment is closer. Overwrite stored depth and return true
    // so the caller can draw the pixel
	bool TestAndSet(int x, int y, float depth) {
		if (x < 0 || x >= m_width || y < 0 || y >= m_height || depth < -1.0f) {
			return false;
		}

		// DrawTriangle3D checks and draws to framebuffer if true
		// Update DB if true and return true/false
		int index = y * m_width + x;

		if (depth < m_depth[index]) {
			m_depth[index] = depth;
			return true;
		}

		return false;
	}

	float Get(int x, int y) const {
		if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
			return 1.0f;
		}

		return m_depth[y * m_width + x];
	}

	int Width() const { return m_width; }
	int Height() const { return m_height; }

  private:
	int m_width;  // width in pixels
	int m_height; // height in pixels

	std::vector<float> m_depth; // linear array storing all depth values
};