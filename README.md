# Fract-ol

A beautiful fractal visualization program written in C using the MiniLibX graphics library. This project explores the fascinating world of mathematical fractals through interactive rendering.

![Fractal Preview](https://img.shields.io/badge/language-C-blue.svg)
![Memory Leaks](https://img.shields.io/badge/memory%20leaks-0-success.svg)

## Table of Contents

- [About](#about)
- [Features](#features)
- [Fractals](#fractals)
- [Installation](#installation)
- [Usage](#usage)
- [Controls](#controls)
- [Examples](#examples)
- [Technical Details](#technical-details)
- [Memory Management](#memory-management)

## About

Fract-ol is a fractal explorer that renders beautiful mathematical sets in real-time. The program allows you to zoom, pan, and explore the infinite complexity of fractals with smooth color gradients and interactive controls.

## Features

- **Real-time Rendering**: Instant fractal visualization
- **Interactive Navigation**: Zoom and pan with mouse and keyboard
- **Smooth Coloring**: Psychedelic color schemes that change with zoom levels
- **Multiple Fractals**: Support for Mandelbrot, Julia, and custom "Parallel Universe" fractals
- **Memory Safe**: Zero memory leaks, verified with Valgrind
- **Customizable Julia Set**: Provide custom parameters for Julia set exploration

## Fractals

### Mandelbrot Set
The classic fractal defined by the iterative formula: `z(n+1) = z(n)² + c`

### Julia Set
A related fractal where the constant `c` is fixed, creating different patterns based on the chosen parameters.

### Parallel Universe
A custom fractal implementation with unique mathematical properties.

## Installation

### Prerequisites

- GCC compiler
- Make
- X11 development libraries
- XExt library
- Math library (libm)
- BSD library (libbsd)

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install gcc make xorg libxext-dev libbsd-dev
```

### Fedora/RHEL
```bash
sudo dnf install gcc make libX11-devel libXext-devel libbsd-devel
```

### Build

Clone the repository and compile:

```bash
git clone <repository-url> fractol
cd fractol
make
```

## Usage

### Basic Syntax

```bash
./fractol <fractal_type> [parameters]
```

### Available Fractals

**Mandelbrot:**
```bash
./fractol mandelbrot
```

**Julia (default parameters):**
```bash
./fractol julia
```

**Julia (custom parameters):**
```bash
./fractol julia <real> <imaginary>
```

**Parallel Universe:**
```bash
./fractol universe
```

### Examples

```bash
# Classic Mandelbrot set
./fractol mandelbrot

# Default Julia set
./fractol julia

# Julia set with custom parameters
./fractol julia -0.8 0.156
./fractol julia 0.285 0.01
./fractol julia -0.4 0.6

# Parallel Universe fractal
./fractol universe
```

## Controls

### Mouse Controls
- **Scroll Up**: Zoom in
- **Scroll Down**: Zoom out
- **Mouse Position**: Zoom target (zooms toward cursor position)

### Keyboard Controls

#### Navigation
- **Arrow Keys**: Pan the view (Left/Right/Up/Down)
- **Z**: Zoom in
- **X**: Zoom out

#### Julia Set Controls (Julia fractal only)
- **A**: Decrease real component of Julia constant
- **S**: Increase real component of Julia constant
- **D**: Decrease imaginary component of Julia constant
- **F**: Increase imaginary component of Julia constant

#### General
- **ESC**: Exit the program
- **Close Window (X)**: Exit the program

## Technical Details

### Compilation Flags
```bash
-Wall -Wextra -Werror
```

### Libraries Used
- MiniLibX (included)
- libX11
- libXext
- libm (math)
- libbsd

### Color Algorithm
The program uses a smooth iteration algorithm with psychedelic coloring:
- Colors shift based on iteration count
- Hue rotation based on zoom level
- Smooth gradients using sine wave interpolation

### Performance
- Efficient pixel-by-pixel calculation
- Optimized iteration counting
- Real-time rendering for interactive exploration

## Memory Management

This project is memory-safe and properly manages all resources:

- **Images**: Destroyed with `mlx_destroy_image()`
- **Windows**: Destroyed with `mlx_destroy_window()`
- **Display**: Closed with `mlx_destroy_display()`
- **MLX pointer**: Freed after cleanup

Verified with Valgrind:
```bash
valgrind --leak-check=full --show-leak-kinds=all ./fractol mandelbrot
# Result: All heap blocks were freed -- no leaks are possible
```

## Project Structure

```
fractol/
├── fractol.h           # Header file with structures and function prototypes
├── makefile            # Build configuration
├── README.md           # This file
├── src/
│   ├── main.c         # Entry point and argument parsing
│   ├── init.c         # Initialization functions
│   ├── render.c       # Rendering and coloring logic
│   ├── events.c       # Event handling (keyboard/mouse)
│   ├── fractals.c     # Fractal calculation algorithms
│   └── utils.c        # Utility functions (strcmp, atof)
└── minilibx-linux/    # Graphics library
```

## Algorithm

### Mandelbrot
```c
z = 0
for each pixel (x, y):
    c = complex number from pixel coordinates
    for i = 0 to max_iterations:
        z = z² + c
        if |z| > 2:
            return smooth_iteration(i, z)
    return -1
```

### Julia
```c
c = fixed complex constant
for each pixel (x, y):
    z = complex number from pixel coordinates
    for i = 0 to max_iterations:
        z = z² + c
        if |z| > 2:
            return smooth_iteration(i, z)
    return -1
```

## Mathematical Concepts

- **Complex Numbers**: Fractals are based on iteration in the complex plane
- **Escape Time Algorithm**: Colors based on how quickly points "escape" to infinity
- **Smooth Iteration**: Uses logarithmic smoothing for gradient colors
- **Zoom Levels**: Can explore from 1x to 1,000,000,000x magnification

## Building from Source

```bash
# Clean previous builds
make clean

# Full rebuild
make re

# Clean everything including MLX
make fclean
```

## Author

**hslim** - *42 Student*

## License

This project is part of the 42 School curriculum.

## Acknowledgments

- 42 School for the project specification
- MiniLibX library creators
- Benoît Mandelbrot for his groundbreaking work on fractals
- Gaston Julia for Julia set mathematics

---

*"Clouds are not spheres, mountains are not cones, coastlines are not circles, and bark is not smooth, nor does lightning travel in a straight line."* - Benoît Mandelbrot
