<p align="center">
  <img src="docs/assets/city-banner.png" alt="City — from the streets to the source" width="100%">
</p>

<p align="center">
  <strong>An open-source open-world game built in C++ with a custom engine.</strong><br>
  Coastal streets. Neon nights. A world built one system at a time.
</p>

<p align="center">
  <a href="#-welcome-to-city">Welcome to City</a> ·
  <a href="#-architecture">Architecture</a> ·
  <a href="#-start-your-engine">Start your engine</a> ·
  <a href="#-the-road-ahead">The road ahead</a>
</p>

---

## 🌴 Welcome to City

**City** is the game. **Engine** is the technology behind it.

Inspired by the freedom and atmosphere of urban sandbox games, City aims for a playable coastal world: streets to drive, pedestrians to bring it to life and neighborhoods that stream as you move. The engine is developed without Unity or Unreal, using focused libraries where they help keep the project manageable.

The project grows one working feature at a time, with an emphasis on readable C++20, explicit ownership and measured performance.

> 🚧 **Early development:** the application currently opens a window, waits for events and exits cleanly. Gameplay and a custom renderer are not implemented yet. The banner is AI-generated concept artwork, not a gameplay screenshot.

<table>
<tr>
<td width="33%" align="center"><strong>🌴 THE WORLD</strong><br><sub>Coastal neighborhoods, traffic and city life.<br>The long-term vision.</sub></td>
<td width="33%" align="center"><strong>⚙️ THE ENGINE</strong><br><sub>C++20, explicit ownership and focused systems.<br>The foundation being built today.</sub></td>
<td width="33%" align="center"><strong>🔓 THE SOURCE</strong><br><sub>Open development, readable code and documented decisions.<br>Follow the build from the beginning.</sub></td>
</tr>
</table>

---

## 🔧 Under the hood

| Area | Available today |
| :--- | :--- |
| 🪟 Window | SDL3 window creation and close-event handling |
| 🛡️ Ownership | RAII for SDL lifetime and window resources |
| 🧩 Boundaries | Public window API with SDL implementation hidden through Pimpl |
| 🚦 Errors | Input validation, exceptions and process exit status |
| 🔧 Build | CMake targets for the `City` executable and `Engine` static library |
| 🔍 Diagnostics | Compiler warnings and AddressSanitizer in Debug on the current Clang setup |

## 🧩 Architecture

```mermaid
flowchart TD
    City["City · executable"] --> Engine["Engine · application loop"]
    Engine --> Window["Window · public API"]
    Engine --> Context["SdlContext · internal RAII owner"]
    Window --> Impl["Window::Impl · private implementation"]
    Impl --> SDL["SDL3 · platform library"]
    Context --> SDL
```

**Ownership follows lifetime.** SDL is initialized before the window is created. The window is destroyed before SDL shuts down, including when an exception interrupts execution.

**Implementation details stay private.** SDL types do not appear in the public engine headers. `SdlContext` lives under `src/`, while `Window::Impl` and its resource deleter stay in `Window.cpp`.

```text
city/
├── engine/
│   ├── include/Engine/          # Public engine API
│   │   ├── Engine.hpp
│   │   └── Window.hpp
│   └── src/
│       ├── Engine.cpp          # Application coordination
│       ├── Window.cpp          # Window implementation
│       └── platform/sdl/
│           ├── SdlContext.hpp  # Internal SDL lifetime owner
│           └── SdlContext.cpp
├── game/
│   └── main.cpp                # Entry point and exit status
├── docs/assets/                # Project artwork
├── CMakeLists.txt
└── LICENSE
```

## 🔑 Start your engine

### Requirements

- **macOS with Apple Silicon** — the current development platform.
- **Apple Clang** and the macOS SDK, provided by Xcode or its Command Line Tools.
- **CMake 4.2 or newer**, **Ninja** and **Git**.
- Internet access for the first configuration: CMake fetches the pinned SDL3 release.

### CLion

1. Open the repository folder in CLion.
2. Select an Apple Clang toolchain with CMake and Ninja.
3. Let CMake configure the project and fetch SDL3.
4. Select **City**, choose **Debug**, then run.

A window titled **City** should open. Close it to end the application.

### Command line

From the repository root:

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target City
./build/debug/City
```

For an optimized build:

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target City
./build/release/City
```

> 🔍 Debug enables AddressSanitizer on the current Clang setup. It helps detect invalid memory accesses; it does not prove that the program is free of memory errors. Use Release for performance measurements.

## 🛠️ Engineering principles

- **Own resources explicitly.** Use RAII and `std::unique_ptr` for automatic cleanup.
- **Express intent.** Prefer `const`, use `constexpr` for compile-time constants and mark important results `[[nodiscard]]`.
- **Keep interfaces focused.** Separate platform details from the public API; introduce abstractions when there is a concrete need.
- **Make failures visible.** Validate inputs, preserve error information and return a failure status when startup fails.
- **Measure before optimizing.** Performance is an engineering goal, not an unverified claim.

## 🛣️ The road ahead

A direction for the project, rather than a release schedule:

- [x] Separate the game executable from the engine library
- [x] Open a window and handle its closure
- [x] Manage SDL and window lifetimes with RAII
- [x] Validate window arguments and propagate errors
- [x] Enable compiler warnings and Debug memory diagnostics
- [ ] Add a native Metal renderer and draw the first triangle
- [ ] Introduce a camera, meshes and a basic asset pipeline
- [ ] Add lighting and materials
- [ ] Build a small playable urban environment
- [ ] Explore asynchronous world streaming and simulation

## 🤝 Contributing

The project is evolving quickly. For substantial changes, open an issue first to discuss the scope. Keep contributions focused and include build or runtime verification where relevant.

---

<p align="center">
  <strong>🌴 From the streets to the source.</strong><br>
  Created by <a href="https://github.com/PanDiMou">PanDiMou</a> · <a href="LICENSE">MIT License</a>
</p>
