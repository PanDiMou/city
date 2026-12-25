<a name="city"></a>

<p align="right">
  <a href="README.md"><img src="docs/assets/headers/switch_fr.svg" alt="Français" width="146" height="36"></a>
</p>

<p align="center">
  <img src="docs/assets/city_banner.png" alt="City — From the streets to the source" width="100%">
</p>

<p align="center">
  <strong>🌴　City · An open-source C++20 application with its own engine　🌴</strong>
</p>

<p align="center">
  <img src="docs/assets/headers/en/stack.svg" alt="C++20 · SDL 3.4.22 · CMake 4.2+ · Ninja · MIT License" width="510">
</p>

<p align="center">
  <a href="#getting-started">🔑 Getting started</a>　·
  <a href="#architecture">🏙️ Architecture</a>　·
  <a href="#memory">🔍 Memory</a>　·
  <a href="#contributing">🤝 Contributing</a>
</p>

---

City opens a **1280 × 720** window and processes SDL3 events. Close the window or choose **Quit** to exit. Pressing <kbd>Esc</kbd> has no effect.

<sub>🌅 The banner is AI-generated concept art. City currently displays an empty window.</sub>

<a name="getting-started"></a>

## ![01 · Getting started](docs/assets/headers/en/start.svg)

### 🍎 Requirements for Macs with Apple silicon

- **Apple Clang and the macOS SDK**, available with Xcode or the Command Line Tools.
- **CMake 4.2 or later**, **Ninja**, and **Git**.

The first time you configure the project, CMake downloads SDL 3.4.22. This step requires an internet connection.

### 🛠️ In CLion

1. Open the repository folder and select a toolchain with **Apple Clang**, **CMake**, and **Ninja**.
2. Wait for CMake to download SDL3 and finish configuring the project.
3. Choose the **Debug** profile and run the `city` target.

### ⌨️ From the terminal

Run these commands from the repository root with `cmake`, `ninja`, and `git` on your `PATH`.

🟢 **Debug**　·　Development

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target city
./build/debug/city
```

<details>
<summary>🚀 <strong>Release</strong>　·　Optimized build</summary>

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

</details>

<a name="architecture"></a>

## ![02 · Engine architecture](docs/assets/headers/en/architecture.svg)

The game configures the window and calls [`engine::run`](engine/src/engine.cpp). The engine manages SDL3 initialization, the event loop, and shutdown.

```mermaid
flowchart TD
    city["city · main()"] --> engine["engine::run"]
    engine --> window["window"]
    engine --> context["sdl_context"]
    window --> native["window::native_window"]
    window -->|events| sdl["SDL3"]
    native --> sdl
    context --> sdl

    classDef game fill:#73174b,stroke:#ff80b5,color:#fff
    classDef core fill:#392875,stroke:#9db6ff,color:#fff
    classDef platform fill:#07524e,stroke:#53dfcf,color:#fff
    class city game
    class engine,window,native,context core
    class sdl platform
```

### ⚙️ [CMake](CMakeLists.txt) targets

| Target | Type | Purpose |
| :--- | :--- | :--- |
| 🎮 `city` | Executable | Configures the window and starts the engine. |
| ⚙️ `engine` | Static library | Exposes `engine::run` and handles SDL3 internally. |
| 🎛️ `city_options` | Interface library | Shares compiler warnings and AddressSanitizer settings between `city` and `engine` without producing a binary. |

<details>
<summary>🔄 <strong>From window creation to shutdown</strong></summary>

1. **Configuration** — In [`game/main.cpp`](game/main.cpp), the game sets all three fields of [`engine::engine_config`](engine/include/engine/engine.hpp). The title must point to a null-terminated UTF-8 string that remains valid throughout the call. Width and height must both be positive.

2. **Startup** — The game calls `engine::run` on the main thread and gives the engine exclusive use of SDL. The engine initializes the video subsystem, creates the window, and checks its ID.

3. **Events** — `window::poll_event()` returns `window_event::close_requested` when SDL signals a request to close this window or quit the application. Other events return `window_event::ignored`. If the queue is empty, the method immediately returns `window_event::none`.

4. **Shutdown** — The engine destroys the window before shutting down SDL. On normal exit, `engine::run` returns `true` and `main()` returns `EXIT_SUCCESS`. If the engine catches a standard exception, it writes a diagnostic to standard error and returns `false`. The game then exits with `EXIT_FAILURE`.

</details>

<details>
<summary>📂 <strong>Project layout</strong></summary>

```text
city/
├── engine/
│   ├── include/engine/         # Public engine API
│   │   └── engine.hpp
│   └── src/
│       ├── engine.cpp          # Application lifecycle
│       └── platform/
│           ├── window.hpp      # Internal window API
│           ├── window.cpp
│           └── sdl/
│               ├── sdl_context.hpp
│               └── sdl_context.cpp
├── game/
│   └── main.cpp                # Game settings and entry point
├── docs/assets/
│   ├── city_banner.png         # Project banner
│   └── headers/                # README headings and badges
├── CMakeLists.txt
├── LICENSE
├── README.md
└── README.en.md
```

</details>

<a name="memory"></a>

## ![03 · Memory diagnostics](docs/assets/headers/en/memory.svg)

**AddressSanitizer** detects memory errors such as out-of-bounds access and use after free.

| Configuration | Default behavior |
| :--- | :--- |
| Debug · Apple Clang, GCC, or Clang using GCC-style flags | AddressSanitizer enabled |
| Debug · MSVC or clang-cl | `/W4` warnings, AddressSanitizer disabled |
| Release · All compilers | AddressSanitizer disabled regardless of the option |

To change the **Debug** setting, add one of these options to your CMake configuration command or CLion profile, then rebuild.

- `-DCITY_ENABLE_ASAN=OFF` disables AddressSanitizer.
- `-DCITY_ENABLE_ASAN=ON` enables it again on supported compilers.

CMake caches your choice in the build directory.

<a name="contributing"></a>

## ![04 · Contributing](docs/assets/headers/en/contribute.svg)

Keep each contribution focused on one goal. Where relevant, explain how you verified the build or the application's behavior.

### ✍️ Coding conventions

- 🏷️ **Naming** — Use `snake_case` for C++ identifiers, source files, and CMake targets.
- 💬 **Language** — Use English for identifiers and French for code comments. Keep both versions of the README in sync.
- 🧰 **C++20** — The game uses `constexpr` and designated initializers for the window settings. `[[nodiscard]]` marks return values that callers should check.
- 🛡️ **Resource management (RAII)** — Neither `window` nor `sdl_context` can be copied or moved. The private `window::native_window` class manages the SDL window with `std::unique_ptr`.

---

<p align="center">
  <strong>🌴　From the streets to the source.　🌊</strong><br>
  <sub>Created by <a href="https://github.com/PanDiMou"><strong>PanDiMou</strong></a>　·　<a href="LICENSE">MIT License</a>　·　<a href="#city">Back to top ↑</a></sub>
</p>
