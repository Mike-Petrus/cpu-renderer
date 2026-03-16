# CPU Renderer (C++)

A cross-platform 3D software renderer built from scratch in C++ using SDL3. 

This project is developed as a structured engineering exercise and portfolio piece. The goal is to understand the complete 3D graphics pipeline — from raw pixels on the CPU to modern GPU rendering.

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

# Project Setup Guide

This guide walks through setting up the development environment for the **cpu-renderer** project using:

* C++
* SDL (SDL3)
* CMake
* Visual Studio Code
* Windows (MSVC) or Linux (GCC)

---

## Resources

* https://code.visualstudio.com/Download - VS Code downloads
* https://visualstudio.microsoft.com/downloads/ - Visual Studio downloads
* https://www.libsdl.org/ - SDL main page
* https://wiki.libsdl.org/SDL3/FrontPage - SDL wiki with tutorials and more
* https://glusoft.com/sdl3-tutorials/ - Many tutorials including installation guides
* https://cmake.org/download/ - CMake downloads

## Overview of Setup Steps

1. Install required tools
2. Install a C++ compiler
3. Install SDL3
4. Install CMake
5. Verify CMake can find SDL3
6. Create GitHub repository
7. Clone repo locally
8. Create `CMakeLists.txt`
9. Build and run a basic SDL window

---

## 1) Install Required Tools

### Install VS Code

Download and install:

* Visual Studio Code

Recommended extensions:

* C/C++
* CMake Tools

## 2) Install a C++ Compiler

You must have a working compiler before using CMake.


### Windows (MSVC)

Download:

* Visit [Visual Studio Downloads](https://visualstudio.microsoft.com/downloads/)
* Scroll down to **All Downloads** > Tools for Visual Studio

Choose:

  * **Build Tools for Visual Studio**

Install:

* **Workload:** Desktop development with C++

**Required Components:**
* MSVC Build Tools (latest)
* Windows SDK
* C++ CMake tools for Windows

Verify installation:

Open **Command Prompt**:

```
cl
```

If installed correctly, you’ll see MSVC version info.

#### Alternative

Download and install Visual Studio
* Visual Studio is a full IDE that includes MSVC and  will allow you to compile your C++ projects
* You can use Visual Studio instead of VS Code but this guide will not cover its specific workflow

---

### Linux

GCC is used in this guide, but **Clang** is also supported.

#### Debian / Ubuntu

```bash
sudo apt update
sudo apt install build-essential
```

#### Arch

```bash
sudo pacman -S base-devel
```

#### Fedora

```bash
sudo dnf groupinstall "Development Tools"
```

Verify:

```bash
g++ --version
```

## 3) Install SDL3

We are using **SDL3** (not SDL2).


### Windows

Download:

* Vist [SDL official website](https://www.libsdl.org/) and check SDL Releases
* Download latest development release: SDL3-devel-X.X.X-VC.zip

Extract somewhere like:

```
C:\Libraries\SDL3
```

You should see these folders:

```
cmake/
include/
lib/
```

---

###  Linux

#### Debian / Ubuntu

If SDL3 is available:

```bash
sudo apt install libsdl3-dev
```

If not available:

* Build SDL3 from source

#### Arch

```bash
sudo pacman -S sdl3
```

#### Fedora

```bash
sudo dnf install SDL3-devel
```

Verify installation:

```bash
sdl3-config --version
```

## 4) Install CMake

### Windows

Download and install:

* Visit [CMake Downloads](https://cmake.org/download/)

Verify:

```
cmake --version
```

---

### Linux

#### Debian / Ubuntu

```bash
sudo apt install cmake
```

#### Arch

```bash
sudo pacman -S cmake
```

#### Fedora

```bash
sudo dnf install cmake
```

## 5) Create the GitHub Repository

On GitHub:

* Create new repo: `cpu-renderer`
* Add:

  * MIT License
  * C++ .gitignore
 
### Add to .gitignore

Make sure your `.gitignore` includes:

```
# Build directories
build/
out/
cmake-build-*/

# CMake
CMakeFiles/
CMakeCache.txt
*.cmake
Makefile

# VS Code
.vscode/

# OS
.DS_Store
Thumbs.db
```

## 6) Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/cpu-renderer.git
cd cpu-renderer
```

### Create Initial Folder Structure

```bash
mkdir src
mkdir external
```

Create:

```
src/main.cpp
CMakeLists.txt
```

## 7) Create CMakeLists.txt

This file sits at the root of the project.

```cmake
cmake_minimum_required(VERSION 3.20)

project(cpu_renderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 CONFIG REQUIRED)

add_executable(cpu_renderer
    src/main.cpp
)

target_link_libraries(cpu_renderer PRIVATE SDL3::SDL3)

if(MSVC)
	target_compile_options(cpu_renderer PRIVATE /W4)
else()
	target_compile_options(cpu_renderer PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Copies SDL3.dll to output directory on Windows
if(WIN32)
	add_custom_command(TARGET cpu_renderer POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
		$<TARGET_FILE:SDL3::SDL3>
		$<TARGET_FILE_DIR:cpu_renderer>
		VERBATIM
	)
endif()
```

## 8) Configure CMake To Find SDL3


**Important:** CMake must be able to locate **SDL3Config.cmake**


###  Windows

Set environment variable:
* Search environvment variables or find it through control panel
* Click Advanced tab -> Environment Variables
* Under System Variables click New...

**Variable name:** SDL3_DIR

**Variable value:** Use the directory where you installed SDL3
```
SDL3_DIR=C:\Libraries\SDL3\cmake
```

Or pass manually when configuring:

```bash
cmake -S . -B build -DSDL3_DIR="C:/Libraries/SDL3/lib/cmake/SDL3"
```

---

###  Linux

If installed via package manager, CMake should find it automatically.

Test:

```bash
cmake --find-package -DNAME=SDL3 -DCOMPILER_ID=GNU -DLANGUAGE=CXX -DMODE=EXIST
```

If no errors appear, you're good.

## 9) Create and build SDL Test Window

#### `src/main.cpp`

```cpp
#include <SDL3/SDL.h>
#include <iostream>

int main(int argc, char* argv[])
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "CPU Renderer",
        800,
        600,
        0
    );

    if (!window)
    {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    bool running = true;
    SDL_Event event;

    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }

        SDL_Delay(16);
    }

    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
```

---

### Build the Project

From project root:

```bash
cmake -S . -B build
cmake --build build
```

Run:

#### Windows

```bash
build\Debug\cpu_renderer.exe
```

#### Linux

```bash
./build/cpu_renderer
```

You should see an empty window.

---
