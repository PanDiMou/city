<p align="right"><a href="README.md"><img src="docs/assets/headers/switch_fr.svg" alt="Français" width="122" height="30"></a></p>

<img src="docs/assets/city_banner.png" alt="City — From the streets to the source" width="100%">

<p align="center">
  <strong>City</strong> is a city-building game in development.<br>
  Its custom engine uses <strong>C++20</strong> and <strong>SDL3</strong>.
</p>

> [!NOTE]
> **Current state** — City opens a blank 1280 × 720 window. The banner shows concept art. Close the window to quit.

## Quick start · Apple silicon Mac

- **Build tools** — Xcode or Command Line Tools, CMake 4.2 or later, and Ninja.
- **Downloads** — Git and an internet connection to fetch City and SDL3.

Run these commands in Terminal.

```sh
git clone https://github.com/PanDiMou/city.git
cd city
cmake -S . -B build/release -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/release --target city
./build/release/city
```

---

<p align="center">
  <a href="docs/guide.en.md">Development guide</a> · <a href="LICENSE">MIT license</a>
</p>
