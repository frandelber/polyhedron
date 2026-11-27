# Polyhedron (OpenGL 3.3 Core)

![Polyhedron](poly.png)

A C++17 OpenGL example rendering a rotating 20-faced regular icosahedron with pastel-colored faces.

## Files

- `polyhedron.cpp` — OpenGL 3.3 Core application (GLFW + GLEW + GLM) generating 20 equilateral triangular faces (60 vertices) with golden-ratio hue-stepped pastel colors (`hsvToRgb`, `s = 0.36`, `v = 0.94`). Press `Esc` or close the window to exit.
- `2polyhedron.cpp` — Renders two 20-face pastel icosahedra side by side (one opaque, one translucent using `GL_BLEND` and two-pass face culling).
- `Makefile` — Builds `polyhedron.out` and `2polyhedron.out` using `g++ -std=c++17 -Wall -Wextra -O2` and `-lglfw -lGLEW -lGL`.

## Build & Run

1. Install dependencies (Ubuntu / Debian):

```bash
sudo apt update
sudo apt install -y git g++ make libglfw3-dev libglew-dev libglm-dev
```

2. Clone the repository:

```bash
git clone https://github.com/frandelber/polyhedron.git
cd polyhedron
```

3. Build and run:

```bash
make        # compiles polyhedron.out and 2polyhedron.out
make run    # runs ./polyhedron.out (single icosahedron)
make run2   # runs ./2polyhedron.out (two icosahedra, one transparent)
make clean  # removes compiled .out binaries
```

## Environment Notes

- **OS:** Ubuntu 24.04 (Wayland session with Xwayland)
- **Dependencies:** `g++`, `make`, `libglfw3-dev`, `libglew-dev`, `libglm-dev`
- **GPU / Driver:** Intel UHD Graphics 620 (`i915` kernel driver) with hardware-accelerated Mesa (`Mesa 25.2.8-0ubuntu0.24.04.5`)
