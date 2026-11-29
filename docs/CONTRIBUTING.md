# CONTRIBUTING.md

## Contribution Guidelines

This project follows strict architectural and style conventions to ensure clarity, maintainability, and future GPU backend compatibility.

All contributors should follow the rules defined below.

---

# Language & Standard

* **C++20**
* No compiler-specific extensions
* Keep code portable (Windows + Linux)

---

# Formatting Rules

* **Tabs for indentation** 
* (4-column width; access modifiers `public:` / `private:` use a 2-space indent via `.clang-format`)
* Formatting is enforced by the root `.clang-format` file
* Opening braces on the same line
* One primary type per file
* Keep lines readable (avoid excessive horizontal sprawl)

Example:

```cpp
if (condition) {
	doSomething();
}
```

---

# Naming Conventions

## Types (Classes / Structs)

**PascalCase**

```cpp
class Renderer;
struct Vec3;
struct Mat4;
```

---

## Functions

**PascalCase**

```cpp
void DrawPixel(int x, int y);
float Dot(const Vec3& a, const Vec3& b);
Mat4 CreatePerspective(float fov, float aspect);
```

---

## Member Variables

Prefix with `m_`

```cpp
class Camera {
  private:
	Vec3 m_position;
	Mat4 m_viewMatrix;
};
```

---

## Constants

Use **ALL_CAPS** with `constexpr`.

```cpp
constexpr float PI = std::numbers::pi_v<float>;
constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;
```

---

# File Organization

Project structure:

```
/renderer
/math
/scene
/platform
/src
```

Includes must use project-root style:

```cpp
#include "math/vec3.h"
#include "renderer/framebuffer.h"
```

Never use relative includes like:

```cpp
#include "../math/vec3.h"
```

---

# Math Conventions (OpenGL-Aligned)

This project intentionally mirrors OpenGL’s mathematical conventions to ensure smooth transition to a GPU backend later.

## Scalar Type

* Use `float`
* Do not use `double` unless explicitly justified

---

## Coordinate System

**Right-handed coordinate system**

* +X → Right
* +Y → Up
* -Z → Forward

---

## Vector Convention

Vectors are treated as column vectors.

Matrix-vector multiplication follows:

    result = M * v

---

## Matrix Convention

* **Column-major matrices**
* Stored in OpenGL-compatible layout

Matrix multiplication order:

```
projection * view * model * position
```

Transforms are applied right-to-left.

---

## Normalized Device Coordinates (NDC)

* Depth range: **-1 to 1**
* Matches traditional OpenGL convention

---

# Memory & Ownership

* Prefer stack allocation
* Use `std::vector` for dynamic arrays
* Use `std::unique_ptr` when ownership is required
* Avoid raw `new` / `delete`

This project focuses on rendering architecture, not manual memory management exercises.

---

# Renderer Architecture Rules

* `/platform` may depend on SDL
* `/renderer` must not depend on SDL
* Rendering logic must remain backend-agnostic

This ensures a clean future transition to an OpenGL backend.

---

# Error Handling

* Use simple error reporting for initialization failures
* Avoid complex exception systems
* Prefer returning `bool` from initialization functions

---

# Commenting Philosophy

Do not comment obvious code.

Do comment:

* Mathematical reasoning
* Projection math
* Transform order
* Coordinate system decisions
* Non-trivial algorithms (e.g., barycentric interpolation)

Comments should explain **why**, not restate **what**.

---

# Optimization Policy

* Prioritize correctness
* Then clarity
* Then performance

No premature optimization.

---

# Pull Requests

Before submitting:

* Code compiles on Windows and Linux
* Formatting rules are followed
* No warnings under `/W4` (MSVC) or `-Wall -Wextra -Wpedantic`

---
