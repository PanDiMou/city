<p align="center">
  <img src="docs/assets/city-banner.png" alt="City — from the streets to the source" width="100%">
</p>

<p align="center">
  <strong>An open-source C++20 application with a custom engine library.</strong><br>
  An SDL3 window, explicit resource ownership and a focused event loop.
</p>

<p align="center">
  <a href="#-welcome-to-city">Welcome to City</a> ·
  <a href="#-architecture">Architecture</a> ·
  <a href="#-start-your-engine">Start your engine</a>
</p>

---

## 🌴 Welcome to City

**City** is the application. **Engine** is its C++20 static library.

The application initializes SDL3, opens a 1280 × 720 window titled **City** and waits for events. Closing the window ends the application. Startup and event errors are reported to the console and result in a failure exit status.

> 🖼️ The banner is AI-generated concept artwork. The running application displays a window; it does not render the scene shown above.

<table>
<tr>
<td width="33%" align="center"><strong>🪟 WINDOW</strong><br><sub>SDL3 window creation<br>and close-event handling.</sub></td>
<td width="33%" align="center"><strong>🛡️ OWNERSHIP</strong><br><sub>RAII-managed resources<br>and automatic cleanup.</sub></td>
<td width="33%" align="center"><strong>🔍 DIAGNOSTICS</strong><br><sub>Compiler warnings<br>and Debug AddressSanitizer.</sub></td>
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

**Thread and lifetime contract.** Call `Engine::run()` on the main thread. Window creation, event handling and destruction stay on that thread. The internal `SdlContext` is the application's single active SDL context and must outlive every SDL resource. These are usage requirements; the code does not enforce thread identity or context uniqueness at runtime.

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

## 🛠️ Code conventions

- **RAII:** `SdlContext` owns SDL initialization; `Window` owns its implementation and native window through `std::unique_ptr`.
- **Explicit ownership:** neither `Window` nor `SdlContext` can be copied or moved.
- **C++20:** compile-time window settings use `constexpr` and designated initialization; important return values use `[[nodiscard]]`.
- **Error handling:** null titles and non-positive dimensions throw `std::invalid_argument`; SDL failures throw `std::runtime_error`. `Engine::run()` catches standard exceptions and reports failure to `main()`.

## 🤝 Contributing

Keep contributions focused and include build or runtime verification where relevant.

---

<p align="center">
  <strong>🌴 From the streets to the source.</strong><br>
  Created by <a href="https://github.com/PanDiMou">PanDiMou</a> · <a href="LICENSE">MIT License</a>
</p>
