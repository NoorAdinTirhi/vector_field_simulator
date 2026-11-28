# VectorField Engine

**VectorField Engine** is a C++ starting point for building top-down simulations and games. It provides a graph-based world representation, responsive UI panes, movable units, visualization through SDL3, and OpenMP-assisted updates.

> The project is under active development and is intended as a reusable simulation engine rather than a finished game.

## Features

- Graph-based spatial model built from nodes and map blocks
- Grid/checker-map implementation with orthogonal and diagonal connections
- Units with action queues and movement state
- Animated interpolation of units between neighboring nodes
- SDL3 rendering for panes, map blocks, and units
- Relative, nested pane layout for UI composition
- Hover and mouse-state tracking
- Randomized unit and movement generation
- OpenMP support for parallelized simulation updates
- CMake build system with debug and sanitized build targets

## Architecture

- **Nodes** represent logical positions in the simulated world.
- **Map blocks** connect nodes to their visual representation.
- **Units** contain position and action state.
- **Models** connect units to drawable shapes.
- **Panes** provide nested, resizable UI regions.
- **Drawer** is the SDL3 rendering abstraction.
- **Reader** manages mouse and window input state.
- **Node maps** coordinate graph updates, units, and models.

```text
Pane
└── Node map
    ├── Map blocks
    │   └── Nodes
    └── Models
        └── Units
```

## Requirements

- A C++26-capable compiler
- CMake 3.16 or newer
- SDL3
- SDL3_ttf
- OpenMP

SDL3 and SDL3_ttf must be discoverable through CMake's `find_package` mechanism.

## Building

Configure and build the standard release-style development build:

```sh
cmake -S . -B build
cmake --build build -j
```

Run the application:

```sh
./build/front_line_game
```

## Build Targets

The provided `Makefile` offers convenient targets:

```sh
# Debug build
make debug

# Address and undefined-behavior sanitizer build
make sanitize

# Debug build followed by GDB
make gdb
```

## Project Layout

```text
include/    Public and internal C++ declarations
src/        Implementation files
main.cpp    SDL application entry point
cmake/      CMake configuration
extern/     External project sources, if present
tests/      Test suite configuration and sources
build/      Generated build output
```

## Current Simulation

At startup, VectorField Engine creates a 192 × 108 checker map inside a resizable top pane. It randomly creates units across map blocks and periodically assigns random movement actions to units whose action queue is empty.

The simulation currently updates at 50 ms intervals. Units interpolate visually while moving between connected nodes and become stationary when their movement completes.

## Controls

- **Mouse movement:** hover detection
- **Left, middle, or right mouse button:** input tracking
- **Window resize:** window and pane layout update
- **Window close:** clean application shutdown

## Development Status

The engine is experimental. Current development areas include:

- Stable unit and map ownership
- Movement and pathfinding improvements
- Simulation and rendering decoupling
- Resizable layout behavior
- Input callbacks and events
- Generic map/block types

## License

No license has been specified yet. Add a `LICENSE` file before distributing or accepting external contributions.
