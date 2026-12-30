# GRACE Engine

**GRACE — Graphics Ray-Tracing Architecture for Computer Entertainment**

[![Linux Build](https://github.com/ironhokage/LucentCore/actions/workflows/linux.yml/badge.svg?branch=main)](https://github.com/ironhokage/LucentCore/actions/workflows/linux.yml)
[![Windows Build](https://github.com/ironhokage/LucentCore/actions/workflows/windows.yml/badge.svg?branch=main)](https://github.com/ironhokage/LucentCore/actions/workflows/windows.yml)

GRACE is a **game-first C++ engine project**. Its purpose is to make games. Rendering, editor tools, assets, animation, physics, audio, scripting, profiling, and deployment are priorities because they support game development—not because GRACE is intended to become a general-purpose platform for unrelated domains.

The long-term rendering direction is **ray-tracing-first**, while retaining rasterization for tasks where it is useful, including supporting passes, tooling, compatibility, and fallback. This describes the intended direction, not the renderer's current implementation: the renderer in the repository today is a conventional rasterization pipeline. Simulation, robotics, and research may reuse suitable engine foundations as secondary extensions, but they must not dictate the core architecture or displace games as the central purpose.

GRACE is in an early stage of development. The current repository contains a working foundation and a small rendering demonstration, not a production-ready engine. Architecture, APIs, and feature coverage are expected to evolve.

> **Repository transition:** the project is branded as GRACE, but the GitHub repository URL, C++ namespace, source filenames, and several internal identifiers still use the legacy name `LucentCore`. These legacy identifiers have not all been renamed.

## What is implemented

The following describes the code currently present in the repository. It distinguishes working foundations from features that are only planned.

### Application and window

- GLFW-based window creation, event polling, and application lifecycle.
- Application update and render loop with per-frame delta time.
- Keyboard, mouse-button, cursor, and scroll-wheel event handling.
- Framebuffer resize handling and swap-chain resize forwarding.
- Native window integration for the supported platform backends.

### Input and camera

- Input state tracking for keyboard and mouse buttons.
- A first-person camera with smoothed movement and rotation.
- Configurable reference axes and handedness.
- Perspective projection and scroll-wheel field-of-view zoom.
- Zoom-sensitive mouse-look behavior.

**Current controls:**

| Input | Action |
| --- | --- |
| W / S | Move forward / backward |
| A / D | Move left / right |
| Q / E | Move up / down |
| Hold either mouse button and move the mouse | Rotate the camera |
| Mouse wheel | Zoom the camera |

### Graphics and rendering

- Diligent Engine render-device, immediate-context, and swap-chain ownership.
- Build-time platform backend integration for Vulkan, Direct3D 12, and Metal.
- A basic HLSL vertex/pixel shader pipeline.
- Depth-enabled graphics pipeline state and indexed drawing.
- GPU vertex, index, constant, and instance buffer creation.
- A scene renderer that draws an instanced grid of geometry.
- Per-instance transforms and texture-array indices.
- A texture-array loader that currently loads four bundled Diligent logo images.

The current demonstration generates a sphere mesh and renders it as an **18 × 18 × 18 instanced grid (5,832 instances)**. It is a rendering and GPU-instancing test scene, not yet a general scene system.

**Important rendering status:** hardware ray tracing, ray-traced lighting, denoising, a frame graph, a PBR material system, and a production renderer are not implemented yet. Rasterization is the current rendering path.

### Meshes and geometry

- CPU-side mesh data containing positions, texture coordinates, normals, and 32-bit indices.
- A mesh interface exposing GPU vertex and index buffers.
- A mesh builder that validates input data and uploads immutable vertex/index buffers.
- Procedural mesh generation currently implemented for:
  - Plane
  - Cube
  - Sphere
  - Cylinder
  - Cone

The mesh builder currently handles GPU buffer creation for the expected vertex layout. It is not yet a general model importer or a complete asset/mesh management system. Torus and capsule are declared in the primitive header but do not yet have implementations.

### Shader and texture utilities

- Shader source files are read from disk and supplied to the graphics pipeline.
- The current renderer uses HLSL shader source.
- Texture loading uses Diligent Engine's texture loader and creates a 2D texture array.
- Texture-array resource binding is performed through the renderer's shader resource binding.

## What is not implemented yet

The following are planned engine capabilities or dependencies, not completed features in the current code:

- A full scene/entity/component system and transform hierarchy.
- General asset management, glTF/model import, and an editor asset browser.
- A complete material system and material editor.
- Gameplay scripting and a game-facing API.
- Skeletal animation, animation graphs, and IK.
- An integrated physics world and gameplay physics layer.
- Audio and spatial audio.
- Editor UI, viewport tools, gizmos, and scene serialization.
- Hardware ray tracing and ray-traced lighting.
- Production profiling, render-graph infrastructure, and automated performance regression tests.
- Packaging and deployment workflows for finished games.

Jolt Physics is included and linked by the build, but a GRACE physics integration is not yet implemented. EnTT headers are present in the dependency tree and exposed to the target, but a complete ECS/scene foundation is not yet implemented. The material source files are currently placeholders.

## Technology

The project currently uses:

- **C++23**
- **CMake**
- **Diligent Engine** for graphics abstraction and rendering
- **GLFW 3** for windowing and input
- **GLM** for mathematics
- **Jolt Physics** as a linked dependency (integration pending)
- **EnTT** headers in the dependency tree (ECS integration pending)

DiligentCore, DiligentTools, DiligentFX, Jolt Physics, and GLM are built from the vendored dependency tree. GLFW is found as a system package when available; otherwise CMake fetches GLFW 3.4.

The graphics backend is selected at build time for the target platform. The command-line selector chooses among backends compiled into that executable:

| Option | Backend |
| --- | --- |
| `--mode VK` or `-m VK` | Vulkan |
| `--mode D3D12` or `-m D3D12` | Direct3D 12 |
| `--mode MTL` or `-m MTL` | Metal |

The current CMake configuration links Vulkan on Linux, Direct3D 12 on Windows, and Metal on macOS. A command-line option cannot enable a backend that was not built into the executable. If no mode is supplied, the command-line code selects the platform's compiled backend.

## Build

### Requirements

- CMake 4.2 or newer.
- A C++ compiler with C++23 support.
- Python 3 (used by DiligentCore's SPIRV-Tools during CMake configuration).
- GLFW 3 development files with a CMake package configuration, unless you want CMake to fetch and build GLFW automatically.
- Platform SDKs and graphics-driver development dependencies for the selected Diligent Engine backend:
  - **Linux (Vulkan):** Vulkan development headers and loader, plus OpenGL/GLX headers for DiligentTools.
  - **Windows (Direct3D 12):** Visual Studio 2022 or 2026 (or VS Build Tools) with the **Desktop development with C++** workload, **Windows 10/11 SDK**, and **C++ ATL for latest build tools (x86 & x64)**. MinGW is not supported for Direct3D 12 builds.
  - **macOS (Metal):** Xcode and the macOS SDK.

The core dependencies other than GLFW are kept under `thirdparty/`.

### Configure and compile

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
```

Run the executable with the backend supported by your build:

```sh
# Linux (Vulkan)
./build/GRACE --mode VK

# Windows (Direct3D 12)
.\\build\\GRACE.exe --mode D3D12

# macOS (Metal)
./build/GRACE --mode MTL
```

The executable location can differ for multi-configuration generators (for example, `.\\build\\Release\\GRACE.exe` with the Visual Studio generator). Consult the CMake output if it is not at the example path.

If CMake cannot locate a system GLFW installation, it fetches and builds GLFW 3.4 through FetchContent. You can also point CMake to an existing package through `CMAKE_PREFIX_PATH`.

## Repository layout

| Path | Purpose |
| --- | --- |
| `engine/` | Engine systems, graphics, camera, input, mesh, geometry, scene rendering, shaders, and textures |
| `main/` | Application entry point and main-loop orchestration |
| `thirdparty/` | Vendored third-party dependencies and their license files |
| `development/` | Learning notes, research, experiments, architecture, decisions, and system documentation |

The `development/` directory records the project's learning process and provides material for understanding the concepts behind the engine. Start at the [Development documentation](development/README.md).

## API documentation

The public engine and application interfaces use Doxygen comments.

Install Doxygen and Graphviz. On Arch Linux:

```sh
sudo pacman -S doxygen graphviz
```

Generate the HTML reference from the repository root:

```sh
doxygen Doxyfile
```

Doxygen writes the HTML output to `docs/api/html/`. Open `docs/api/html/index.html` in a browser. Re-run `doxygen Doxyfile` after changing documented code. Graphviz enables generated class diagrams.

To inspect or customize the configuration, edit `Doxyfile`. The [Doxygen manual](https://www.doxygen.nl/manual/) documents its configuration and markup.

## Contributing and learning

GRACE is being developed as a learning project as well as a game engine. The development notes aim to explain the underlying ideas in plain language, connect them to the implementation, record experiments and mistakes, and leave useful paths for future readers.

See [CONTRIBUTING.md](CONTRIBUTING.md) for contribution guidelines, and the [development guide](development/README.md) for the documentation structure and suggested learning workflow.

## Licensing

The project is distributed under the MIT License; see [LICENSE](LICENSE). Third-party dependencies retain their own licenses. See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) and the license files preserved in each dependency directory.
