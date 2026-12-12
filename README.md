# CPU Renderer (C++)

A cross-platform 3D software renderer and physics sandbox built from scratch in C++20 using SDL3.

This project is developed as a structured engineering exercise and portfolio piece. The goal is to build and understand a complete real-time 3D engine on the CPU. Starting from raw pixels and lighting to textured meshes, rigid-body physics, and multi-threaded rasterization.

https://github.com/user-attachments/assets/6e700859-c77d-494f-8cc9-dbb8dcf5f3d3

---

## Milestones

### Milestone 1 - Software Renderer (Completed)
- CPU-based barycentric rasterizer
- Z-buffer (depth buffering) & back-face culling
- Per-pixel Lambert diffuse + Blinn-Phong specular lighting
- 4 independently rotating cubes with distinct materials
- Interactive spherical orbit camera
- Clean modular architecture
- **Release tag:** `v1.0-software-renderer`

### Milestone 2 - Asset Pipeline & Texturing (Next Focus)
- `.obj` mesh parser (`v`, `vt`, `vn`, `f`)
- Per-vertex smooth normals (Phong normal interpolation)
- UV texture mapping & sampling
- Perspective-correct (`1/w`) attribute interpolation
- **Release target:** `v2.0-textured-renderer`

### Milestone 3 - CPU Physics Sandbox & Parallel Engine (Planned)
- Fixed-timestep simulation loop & `SceneObject` / `RigidBody` architecture
- Procedural primitives (spheres, planes) & rigid-body collision resolution
- 3D spatial hash grid & C++20 multithreaded tile-based rasterizer
- Interactive physics capstone (OBB/SAT stacking rigid bodies or SPH fluid simulation)
- **Release target:** `v3.0-physics-sandbox`

---

## Controls

- **Mouse 2 Drag:** Orbit camera around target
- **Mouse 1 Drag / WASD:** Pan parallel to the screen plane
- **Scroll Wheel:** Zoom in / out
- **R:** Reset camera to default view
- **Esc:** Exit

---

## Tech Stack

- **Language:** C++20
- **Windowing & Presentation:** SDL3
- **Math:** `linalg.h` (column-major, OpenGL-aligned conventions)
- **Build System:** CMake
- **Editor:** VS Code
- **Compiler (Windows):** MSVC
- **Compiler (Linux):** GCC/Clang
- **Target Platforms:** Windows + Linux

---

## Getting Started

Read the **[Project Setup Guide](docs/SETUP_GUIDE.md)** for help setting up your environment on both Windows and Linux.

---

## Build Instructions

### Prerequisites
Ensure the following are installed:
- C++20 compiler (MSVC on Windows, GCC/Clang on Linux)
- CMake
- SDL3
> **Note:** Ensure SDL3 headers and libraries are visible to CMake.

### Clone the Repository
```bash
git clone <repo-url>
cd cpu-renderer
```

### Configure and Build
```bash
cmake -B build
cmake --build build --config Release
```
> **Note:** Use a **Release** build for real-time framerates — software rasterization runs 10–30× slower in unoptimized Debug builds.

The executable will be generated inside the `build/` directory (`build/Release/cpu_renderer.exe` on Windows).

---

## Development Plan

### Phase 1 - Platform Layer
Tag: `v0.1-platform`
- SDL3 Window
- Event Loop
- Timing
- Clear Screen
> **Goal:** Establish cross-platform window + main loop.

### Phase 2 - Software Framebuffer
Tag: `v0.2-framebuffer`
- Pixel Buffer
- DrawPixel
- Clear Function
- Present buffer to SDL texture
> **Goal:** Manual control of every pixel.

### Phase 3 - Rasterization Foundations
Tag: `v0.3-triangles`
- Line Drawing `Bresenham`
- Triangle outline
- Filled Triangle
> **Goal:** Understand 2D rasterization.

### Phase 4 - 3D Math
Tag: `v0.4-math`
- `Vec3` `Vec4`
- Dot Product
- Cross Product
- Mat4
- Translation, Rotation, Scale
> **Goal:** Mathematical foundation for 3D graphics.

### Phase 5 - 3D Pipeline
Tag: `v0.5-wireframe`
- Model Matrix
- View Matrix
- Projection Matrix
- Perspective Divide
- Screen Mapping
- Wireframe Cube
> **Goal:** Transform 3D coordinates into 2D screen space.

### Phase 6 - Real Rasterizer
Tag: `v0.6-depth`
- Barycentric Triangle Fill
- Back-Face Culling
- Z-Buffer
> **Goal:** Implement a functional software rasterizer.

### Phase 7 - Lighting
Tag: `v0.7-lighting`
- Normals
- Diffuse Shading `Lambert`
- Specular Shading `Blinn-Phong`
- Per-Pixel Shading
> **Goal:** Real-time lighting on CPU.

### Phase 8 - Scene Polish
Tag: `v1.0-software-renderer`
- 4 Cubes
- Independent Rotation
- Different Materials
- Interactive Orbit Camera
> **Goal:** Complete Milestone 1 software-rendered scene.

### Phase 9 - `.obj` Loading & Smooth Normals
Tag: `v1.1-obj-loader`
- Wavefront `.obj` parser (`v`, `vt`, `vn`, `f`)
- Per-vertex normals & UV attributes in `Mesh`
- Smooth normal interpolation across triangles
> **Goal:** Load and smoothly shade arbitrary external 3D models.

### Phase 10 - Texture Mapping
Tag: `v2.0-textured-renderer`
- Image loading & `Texture` sampler
- UV coordinate interpolation
- Perspective-correct (`1/w`) attribute interpolation
- Textured Blinn-Phong shading
> **Goal:** Complete Milestone 2 textured software renderer.

### Phase 11 - Scene & Physics Loop
Tag: `v2.1-physics-loop`
- Fixed-timestep physics accumulator
- `SceneObject` & `RigidBody` architecture
- Gravity & semi-implicit Euler integration
- 3D debug wireframe & velocity overlays
> **Goal:** Decouple simulation timing from rendering framerate.

### Phase 12 - Rigid-Body Collisions
Tag: `v2.2-collisions`
- Procedural `CreateSphere()` & `CreatePlane()` meshes
- Sphere-sphere, plane, and AABB collision detection
- Impulse-based collision response & restitution
> **Goal:** Interactive multi-object bouncing arena.

### Phase 13 - Parallel Engine & Spatial Partitioning
Tag: `v2.3-parallel-engine`
- Frame-time profiling & benchmarks
- 3D spatial hash grid for broad-phase collision culling
- Persistent C++20 thread pool
- Lock-free 64×64 tile-based parallel rasterizer
> **Goal:** Scale simulation and rendering across all CPU cores.

### Phase 14 - Physics Sandbox Capstone
Tag: `v3.0-physics-sandbox`
- Rotating rigid-body collisions (OBB / Separating Axis Theorem) **or** CPU fluid simulation (Smoothed Particle Hydrodynamics)
- Interactive toy demos using loaded textured assets
> **Goal:** Complete Milestone 3 interactive CPU physics sandbox.

---

## Project Structure

```
/docs
    ├── CONTRIBUTING.md
    └── SETUP_GUIDE.md

/external
    └── linalg.h

/math
    ├── color.h
    ├── math_types.h
    ├── math_utils.h
    ├── projection.h
    └── transform.h

/renderer
    ├── depthbuffer.h
    ├── draw.h / draw.cpp
    ├── framebuffer.h
    └── rasterizer.h / rasterizer.cpp

/scene
    ├── camera.h / camera.cpp
    ├── light.h
    ├── material.h
    ├── mesh.h / mesh.cpp
    └── obj_loader.h / obj_loader.cpp

/src
    └── main.cpp

/assets
    └── test_mine.obj

/physics (Planned - Milestone 3)
```

---

## Learning Goals
- Understand the complete 3D rendering pipeline from first principles.
- Implement rasterization, lighting, and perspective-correct texture mapping on the CPU.
- Build real-time rigid-body physics, collision detection, and spatial partitioning systems.
- Profile and parallelize CPU workloads using C++20 multithreading and cache-friendly tile rendering.
- Design clean, modular, cross-platform C++ projects with CMake.
