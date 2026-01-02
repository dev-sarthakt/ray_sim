## Note : This code is a pure chaos...


# Ray Simulator (C++/SDL3)

A low-level 2D ray casting and shadow simulation built from scratch in C++ using SDL3, without any rendering engine abstractions.
This project demonstrates geometric ray–circle intersection, angular shadow computation, and concurrent rendering using std::async.

No OpenGL. No shaders. Just math, pixels, and pain.


## Features

 Dynamic light source controlled by mouse position

 Orbiting planet casting real-time shadows

 Accurate shadow cone calculation using trigonometry

 Multi-threaded rendering with std::async

 Manual pixel plotting via SDL surfaces (no renderer API)

 Angle-based partial circle rendering (arcs, not full circles)


## Core Concepts Used

Ray casting & angular geometry

Trigonometric shadow boundaries (asin, atan2)

Circle–circle intersection math

SDL surface manipulation

Asynchronous task execution (std::future)

Real-time input handling (mouse tracking)


## Multithreading Note

Rendering is split across async tasks:

Light rays

Shadow rays

Sun

Planet

Note: SDL surfaces are not thread-safe. This project works because tasks are synchronized immediately with .get(), but this is experimental and educational, not production-safe.


## Why This Project Exists

This is not a game engine it's a learning-first, math-heavy graphics experiment


## MIT License

Do whatever you want with it ;)


## Build & Run

### Fedora
```bash
sudo dnf install SDL3-devel -y
g++ ray_tracing.cpp -o rt.out $(pkg-config --cflags --libs sdl3)
./rt.out
```

## Runtime

<img width="640" height="512" alt="Screenshot from 2026-01-02 21-02-26" src="https://github.com/user-attachments/assets/f64988ac-322c-416b-b0a8-ed2d0b6f2e91" />
