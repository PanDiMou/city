# City · English guide

[Back to the README](../README.en.md) · [Français](guide.fr.md)

Close the window or choose **Quit** to exit City. Pressing <kbd>Esc</kbd> has no effect.

<sub>🌅 The banner is AI-generated concept art. City currently displays an empty window.</sub>

### 🍎 Requirements for Macs with Apple silicon

Apple Clang, macOS SDK, CMake 4.2+, Ninja and Git.

> [!NOTE]
> 🌐 The initial SDL3 download requires an internet connection.

### 🛠️ In CLion

1. Open the repository folder and select a toolchain with **Apple Clang**, **CMake**, and **Ninja**.
2. Wait for CMake to download SDL3 and finish configuring the project.
3. Choose the **Debug** profile and run the `city` target.

## Build commands

Run from the repository root with CMake 4.2+, Ninja and Git.

## Debug

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target city
./build/debug/city
```

## Release

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

## ASan

**AddressSanitizer** detects memory errors such as out-of-bounds access and use after free.

Debug builds use AddressSanitizer by default with GCC and GNU-style Clang drivers. MSVC, clang-cl and Release builds omit it.

To change the **Debug** setting, add one of these options to your CMake configuration command or CLion profile, then rebuild.

- 🟠 `-DCITY_ENABLE_ASAN=OFF` disables AddressSanitizer.
- 🟢 `-DCITY_ENABLE_ASAN=ON` enables it again on supported compilers.

> [!TIP]
> CMake caches your choice in the build directory.

## Architecture and lifecycle

The game sets the window parameters and target loop frequency, then calls [`engine::run`](../engine/src/engine.cpp). The engine manages SDL3 initialization, the event loop, and shutdown.

```mermaid
flowchart TD
    city["city · main()"] --> engine["engine::run"]
    engine --> timer["core::clock"]
    engine --> pacer["core::frame_pacer"]
    engine --> window["window"]
    engine --> context["sdl_context"]
    window --> native["window::native_window"]
    window -->|events| sdl["SDL3"]
    native --> sdl
    context --> sdl

    classDef game fill:#73174b,stroke:#ff80b5,color:#fff
    classDef core fill:#30255c,stroke:#c6a9ff,color:#fff
    classDef platform fill:#07524e,stroke:#53dfcf,color:#fff
    classDef timing fill:#543149,stroke:#ffbd81,color:#fff
    class timer,pacer timing
    class city game
    class engine,window,native,context core
    class sdl platform
```

### ⚙️ [CMake](../CMakeLists.txt) targets

| Target | Type | Purpose |
| :--- | :--- | :--- |
| 🎮 `city` | Executable | Sets the window parameters and target frequency, then starts the engine. |
| ⚙️ `engine` | Static library | Exposes `engine::run` and handles SDL3 internally. |
| 🎛️ `city_options` | Interface library | Shares compiler warnings and AddressSanitizer settings between `city` and `engine` without producing a binary. |

### ⏱️ Loop timing

In [`game/main.cpp`](../game/main.cpp), `target_frequency = 30` sets a target interval of **33.33 ms** between the starts of consecutive iterations. This includes time spent processing events. The actual rate depends on the workload and when the operating system wakes the thread.

<img src="assets/panels/en/timing.svg" alt="Example at 30 Hz with 8 ms of work and 25.33 ms until the next deadline." width="100%">

### One engine loop iteration

<img src="assets/panels/en/loop.svg" alt="clock.tick() measures elapsed time. If process_events(window) reports a close request, the engine destroys the window and shuts down SDL. Otherwise it calls update(elapsed_time), then pacer.wait() before the next measurement." width="100%">

1. 🎛️ **Configuration** — In [`game/main.cpp`](../game/main.cpp), the game sets all four fields of [`engine::engine_config`](../engine/include/engine/engine.hpp). The title must point to a null-terminated UTF-8 string that remains valid throughout the call. Width and height must both be positive. The pacer rejects frequencies below 1 Hz or too high for the clock’s resolution.

2. 🚀 **Startup** — The game calls `engine::run` on the main thread and gives the engine exclusive use of SDL. The engine validates the frequency before initializing SDL. It then creates the window, checks its ID and calls `pacer.reset()` to exclude startup time from the first period.

3. ⏱️ **Timing** — At the start of each iteration, [`clock::tick()`](../engine/src/core/clock.cpp) uses `std::chrono::steady_clock` to measure the time since the previous call. The first interval starts after window creation.

4. 🎮 **Events** — `process_events()` calls [`window::poll_event()`](../engine/src/platform/window.cpp) until the queue is empty (`none`). It skips events marked `ignored`. A request to close the window or quit the application (`close_requested`) ends the loop without calling `update()` or `pacer.wait()`.

5. 🔄 **Simulation** — [`update(elapsed_time)`](../engine/src/engine.cpp) receives elapsed time in seconds. The `delta_time` type is an alias for `std::chrono::duration<double>`. The function is currently empty.

6. 🌙 **Pacing** — [`frame_pacer::wait()`](../engine/src/core/frame_pacer.cpp) uses `std::this_thread::sleep_until` to wait for the next deadline without busy-waiting. If the following deadline has already passed, the pacer reschedules from the current time to avoid a burst of catch-up iterations.

7. 🏁 **Shutdown** — The engine destroys the window before shutting down SDL. On normal exit, `engine::run` returns `true` and `main()` returns `EXIT_SUCCESS`. If the engine catches a standard exception, it writes a diagnostic to standard error and returns `false`. The game then exits with `EXIT_FAILURE`.

```text
city/
├── engine/
│   ├── include/engine/         # Public engine API
│   │   └── engine.hpp
│   └── src/
│       ├── engine.cpp          # Application lifecycle
│       ├── core/
│       │   ├── clock.hpp
│       │   ├── clock.cpp
│       │   ├── frame_pacer.hpp
│       │   └── frame_pacer.cpp
│       └── platform/
│           ├── window.hpp      # Internal window API
│           ├── window.cpp
│           └── sdl/
│               ├── sdl_context.hpp
│               └── sdl_context.cpp
├── game/
│   └── main.cpp                # Game settings and entry point
├── docs/
│   ├── guide.fr.md
│   ├── guide.en.md
│   └── assets/
│       ├── city_banner.png         # Project banner
│       ├── panels/                 # README panels
│       └── headers/                # README headings and badges
├── CMakeLists.txt
├── LICENSE
├── README.md
└── README.en.md
```

## Contributing

Keep each contribution focused on one goal. Where relevant, explain how you verified the build or the application's behavior.

Use snake_case, English identifiers and French code comments. Keep both READMEs in sync. In `game/main.cpp`, the configuration uses `constexpr` and designated initializers. Neither `window` nor `sdl_context` can be copied or moved.
