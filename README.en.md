<a name="city"></a>

<p align="right"><a href="README.md"><img src="docs/assets/headers/switch_fr.svg" alt="Français" width="122" height="30"></a></p>

<img src="docs/assets/city_banner.png" alt="City — From the streets to the source" width="100%">

<a href="LICENSE"><img src="docs/assets/panels/en/intro.svg" alt="An open-source C++20 application with its own engine · C++20 · SDL 3.4.22 · CMake 4.2+ · Ninja · MIT" width="100%"></a>

<p align="center"><a href="#getting-started"><img src="docs/assets/panels/en/nav_0.svg" alt="01  /  Start" width="21%"></a>
<a href="#architecture"><img src="docs/assets/panels/en/nav_1.svg" alt="02  /  Architecture" width="21%"></a>
<a href="#memory"><img src="docs/assets/panels/en/nav_2.svg" alt="03  /  Memory" width="21%"></a>
<a href="#contributing"><img src="docs/assets/panels/en/nav_3.svg" alt="04  /  Contribute" width="21%"></a></p>

<img src="docs/assets/panels/en/overview.svg" alt="WINDOW 1280 × 720 · LOOP TARGET 30 Hz · TARGET INTERVAL 33.33 ms" width="100%">

<a href="docs/guide.en.md"><img src="docs/assets/panels/en/welcome.svg" alt="The City window Text guide  ↗ City opens a 1280 × 720 window. Close it or choose Quit to exit. Pressing Esc has no effect. The banner is AI-generated concept art. The engine does not draw a scene in the window yet." width="100%"></a>

<br>
<a name="getting-started"></a>
<img src="docs/assets/headers/en/start.svg" alt="01 · Getting started" width="100%">

<img src="docs/assets/panels/en/mac.svg" alt="Mac with Apple silicon Install Xcode or the Command Line Tools for Apple Clang and the macOS SDK. During initial configuration, CMake uses Git to download SDL3. This requires an internet connection." width="100%">

<img src="docs/assets/panels/en/setup.svg" alt="Apple Clang Xcode or the Command Line Tools provide the macOS SDK. Build tools The commands below use CMake 4.2 or later, Ninja and Git. SDL 3.4.22 CMake fetches the release-3.4.22 tag using FetchContent." width="100%">

<img src="docs/assets/panels/en/ide.svg" alt="CLion 01   Open Open the folder containing City’s top-level CMakeLists.txt. 02   Configure Select Apple Clang, CMake and Ninja in the toolchain settings. Wait for CMake to finish configuring SDL3 and City. 03   Run Select the Debug profile and run the city target." width="100%">

Run from the repository root with CMake, Ninja and Git on your `PATH`.

**🩷 Debug**

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/debug --target city
./build/debug/city
```

**🟠 Release**

```sh
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

<br>
<a name="architecture"></a>
<img src="docs/assets/headers/en/architecture.svg" alt="02 · Engine architecture" width="100%">

<a href="engine/src/engine.cpp"><img src="docs/assets/panels/en/flow.svg" alt="The game calls engine::run to handle timing, the window and SDL3." width="100%"></a>

<a href="CMakeLists.txt"><img src="docs/assets/panels/en/targets.svg" alt="CMake targets CMakeLists.txt  ↗ city Executable that sets the window and loop parameters, then calls engine::run. engine Static library that processes events and controls loop timing. Its public interface is independent of SDL3. city_options An INTERFACE target that shares warning and ASan options between city and engine without producing a binary." width="100%"></a>

<a href="game/main.cpp"><img src="docs/assets/panels/en/rate.svg" alt="Loop timing game/main.cpp  ↗ In game/main.cpp, target_frequency = 30 sets a target of 33.33 ms between the starts of two iterations. Event processing and the call to update() use part of that interval. If the deadline has passed, pacer.wait() returns immediately. The actual loop rate can vary." width="100%"></a>

<img src="docs/assets/panels/en/timing.svg" alt="Example at 30 Hz with 8 ms of work and 25.33 ms until the next deadline." width="100%">

<a href="engine/src/engine.cpp"><img src="docs/assets/panels/en/loop.svg" alt="clock.tick() measures elapsed time. If process_events(window) reports a close request, the engine destroys the window and shuts down SDL. Otherwise it calls update(elapsed_time), then pacer.wait() before the next measurement." width="100%"></a>

<details>
<summary><img src="docs/assets/panels/en/steps.svg" alt="Engine lifecycle Expand  ↓ The engine checks the frequency before starting SDL. A close request skips update() and pacer.wait()." width="100%"></summary>

<img src="docs/assets/panels/en/lifecycle.svg" alt="Configuration — In game/main.cpp, the game sets all four fields of engine::engine_config. The title must point to a null-terminated UTF-8 string that remains valid throughout the call. Width and height must both be positive. The pacer rejects frequencies below 1 Hz or too high for the clock’s resolution. Startup — The game calls engine::run on the main thread and gives the engine exclusive use of SDL. The engine validates the frequency before initializing SDL. It then creates the window, checks its ID and calls pacer.reset() to exclude startup time from the first period. Timing — At the start of each iteration, clock::tick() uses std::chrono::steady_clock to measure the time since the previous call. The first interval starts after window creation. Events — process_events() calls window::poll_event() until the queue is empty (none). It skips events marked ignored. A request to close the window or quit the application (close_requested) ends the loop without calling update() or pacer.wait(). Simulation — update(elapsed_time) receives elapsed time in seconds. The delta_time type is an alias for std::chrono::duration&lt;double&gt;. The function is currently empty. Pacing — frame_pacer::wait() uses std::this_thread::sleep_until to wait for the next deadline without busy-waiting. If the following deadline has already passed, the pacer reschedules from the current time to avoid a burst of catch-up iterations. Shutdown — The engine destroys the window before shutting down SDL. On normal exit, engine::run returns true and main() returns EXIT_SUCCESS. If the engine catches a standard exception, it writes a diagnostic to standard error and returns false. The game then exits with EXIT_FAILURE." width="100%">

</details>

<p align="center"><a href="engine/include/engine/engine.hpp"><img src="docs/assets/panels/en/config.svg" alt="engine.hpp" width="21%"></a>
<a href="engine/src/core/clock.cpp"><img src="docs/assets/panels/en/clock.svg" alt="clock.cpp" width="21%"></a>
<a href="engine/src/core/frame_pacer.cpp"><img src="docs/assets/panels/en/pacer.svg" alt="frame_pacer.cpp" width="21%"></a>
<a href="engine/src/platform/window.cpp"><img src="docs/assets/panels/en/window.svg" alt="window.cpp" width="21%"></a></p>

<details>
<summary><img src="docs/assets/panels/en/layout.svg" alt="Project layout" width="100%"></summary>

<img src="docs/assets/panels/en/tree.svg" alt="city/ ├── engine/ │   ├── include/engine/         # Public engine API │   │   └── engine.hpp │   └── src/ │       ├── engine.cpp          # Application lifecycle │       ├── core/ │       │   ├── clock.hpp │       │   ├── clock.cpp │       │   ├── frame_pacer.hpp │       │   └── frame_pacer.cpp │       └── platform/ │           ├── window.hpp      # Internal window API │           ├── window.cpp │           └── sdl/ │               ├── sdl_context.hpp │               └── sdl_context.cpp ├── game/ │   └── main.cpp                # Game settings and entry point ├── docs/ │   ├── guide.fr.md │   ├── guide.en.md │   └── assets/ │       ├── city_banner.png         # Project banner │       ├── panels/                 # README panels │       └── headers/                # README headings and badges ├── CMakeLists.txt ├── LICENSE ├── README.md └── README.en.md" width="100%">

</details>

<br>
<a name="memory"></a>
<img src="docs/assets/headers/en/memory.svg" alt="03 · Memory diagnostics" width="100%">

<img src="docs/assets/panels/en/asan.svg" alt="AddressSanitizer AddressSanitizer (ASan) checks memory accesses while the program runs. It can report an out-of-bounds read or a write to memory that has already been freed." width="100%">

<img src="docs/assets/panels/en/diagnostics.svg" alt="Debug · ASan ASan defaults to on for Apple Clang, GCC and Clang in GNU mode. Debug · MSVC The project enables /W4 without ASan for MSVC and clang-cl. Release The project does not enable ASan in Release." width="100%">

These Debug options apply to compilers that accept GCC-style flags. CMake caches your choice in `build/debug`.

**Disable ASan**

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCITY_ENABLE_ASAN=OFF
cmake --build build/debug --target city
```

**Re-enable ASan**

```sh
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCITY_ENABLE_ASAN=ON
cmake --build build/debug --target city
```

<br>
<a name="contributing"></a>
<img src="docs/assets/headers/en/contribute.svg" alt="04 · Contributing" width="100%">

<img src="docs/assets/panels/en/rules.svg" alt="Coding conventions Keep each contribution focused on one goal. State how you checked it, including the build profile and observed behavior. When behavior changes, update both READMEs." width="100%">

<img src="docs/assets/panels/en/conventions.svg" alt="Naming — snake_case for identifiers, source files and targets · Languages — English identifiers and French code comments · C++20 — constexpr, designated initializers and [[nodiscard]] · RAII — Native window ownership with std::unique_ptr" width="100%">

<img src="docs/assets/panels/en/ownership.svg" alt="Configuration and resources In game/main.cpp, constexpr fixes the configuration at compile time. Designated initializers name each field. Neither window nor sdl_context can be copied or moved. The window is destroyed before SDL shuts down." width="100%">

<img src="docs/assets/panels/en/signature.svg" alt="From the streets to the source." width="100%">

<p align="center"><a href="https://github.com/PanDiMou"><img src="docs/assets/panels/en/author.svg" alt="PanDiMou" width="21%"></a>
<a href="LICENSE"><img src="docs/assets/panels/en/license.svg" alt="MIT License" width="21%"></a>
<a href="docs/guide.en.md"><img src="docs/assets/panels/en/guide.svg" alt="Text guide" width="21%"></a>
<a href="#city"><img src="docs/assets/panels/en/top.svg" alt="Back to top ↑" width="21%"></a></p>
