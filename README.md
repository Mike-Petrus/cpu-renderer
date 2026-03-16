# CPU Renderer (C++)

A cross-platform 3D software renderer built from scratch in C++ using SDL3. 

This project is developed as a structured engineering exercise and portfolio piece. The goal is to understand the complete 3D graphics pipeline — from raw pixels on the CPU to modern GPU rendering.

<!--
![Software Renderer Demo](docs/placeholder.gif)
> *Placeholder: A GIF of your Milestone 1 wireframe/shaded cubes rotating.*
-->

---

## Milestones

### Milestone 1 - Software Renderer (Current Focus)
* CPU-based rasterizer
* Z-buffer (depth buffering)
* Diffuse + specular lighting
* 3–4 independently rotating cubes
* Camera movement
* Clean modular architecture
* **Release target:** `v1.0-software-renderer`

### Milestone 2 - GPU Backend (Planned)
* Replace CPU rasterizer with OpenGL
* Write vertex + fragment shaders
* Maintain same scene architecture
* Compare CPU vs GPU pipelines

### Milestone 3 - Mini Engine Layer (Planned)
* Camera + input system
* Mesh loading (`.obj`)
* Simple scene management
* Small interactive demo

---

## Tech Stack

* **Language:** C++
* **Windowing:** SDL3
* **Build System:** CMake
* **Editor:** VS Code
* **Compiler (Windows):** MSVC
* **Target Platforms:** Windows + Linux

---

## Getting Started
Read the **[Project Setup Guide](docs/SETUP_GUIDE.md)** for help setting up your environment on both Windows and Linux**

---

## Build Instructions

### Prerequisites
Ensure the following are installed:
* C++ compiler (MSVC on Windows, GCC/Clang on Linux)
* CMake
* SDL3
> **Note:** Ensure SDL3 headers and libraries are visible to CMake.

### Clone the Repository
```bash
git clone <repo-url>
cd cpu-renderer
```

### Configure and Build
```bash
cmake -B build
cmake --build build
```
The executable will be generated inside the build/ directory

---

## Development Plan

### Phase 1 - Platform Layer
Tag: `v0.1-platform`
* SDL3 Window
* Event Loop
* Timing
* Clear Screen
> **Goal:** Establish cross-platform window + main loop.

### Phase 2 - Software Framebuffer
Tag: `v0.2-framebuffer`
* Pixel Buffer
* DrawPixel
* Clear Function
* Present buffer to SDL texture
> **Goal:** Manual control of every pixel.

### Phase 3 - Rasterization Foundations
Tag: `v0.3-triangles`
* Line Drawing `Bresenham`
* Triangle outline
* Filled Triangle
> **Goal:** Understand 2D rasterization.

### Phase 4 - 3D Math
Tag: `v0.4-math`
* `Vec3` `Vec4`
* Dot Product
* Cross Product
* Mat4
* Translation, Rotation, Scale
> **Goal:** Mathematical foundation for 3D graphics.

### Phase 5 - 3D Pipeline
Tag: `v0.5-wireframe`
* Model Matrix
* View Matrix
* Projection Matrix
* Perspective Divide
* Screen Mapping
* Wireframe Cube
> **Goal:** Transform 3D coordinates into 2D screen space.

### Phase 6 - Real Rasterizer
Tag: `v0.6-depth`
* Barycentric Triangle Fill
* Back-Face Culling
* Z-Buffer
> **Goal:** Implement a functional software rasterizer

### Phase 7 - Lighting
Tag: `v0.7-lighting`
* Normals
* Diffuse Shading `Lambert`
* Specular Shading `Blinn-Phong`
* Per-Pixel Shading
> **Goal:** Real-time lighting on CPU

### Phase 8 - Scene Polish
Tag: `v1.0-software-renderer`
* 3-4 Cubes
* Independent Rotation
* Different Materials
* Camera Movement
> **Goal:** Complete software-rendered scene

---

## Project Structure

```
/renderer
    ├── framebuffer.h
    ├── depthbuffer.h
    └── rasterizer.h

/math
    ├── vec2.h
    ├── vec3.h
    ├── vec4.h
    └── mat4.h

/scene
    ├── camera.h
    ├── mesh.h
    ├── transform.h
    └── material.h

/platform
    ├── window.h
    └── input.h

/src
    └── main.cpp
```

## Learning Goals
* Understand the full 3D rendering pipeline.
* Implement rasterization from first principles.
* Build cross-platform C++ projects with CMake.
* Design renderer abstractions for future backend replacement.
* Bridge software rendering to GPU rendering.

---