# SensorConfigClasses

## Build

```sh
# Configure (from repo root)
cmake -B build -S . -G Ninja
# Build
cmake --build build
# Qt Creator alternative: open CMakeLists.txt directly
```

## Qt + CMake

- C++17, Qt5 or Qt6 (Widgets only). `CMAKE_AUTOMOC`/`AUTOUIC`/`AUTORCC` are ON — no need to list generated files.
- Kit used: Qt 6.7.2 MinGW 64-bit (`.user` file), Ninja generator, Debug & Release presets under `build/`.
- When adding new `.cpp`/`.h` sources, add them to the `qt_add_executable(... MANUAL_FINALIZATION ...)` call on line 23 of `CMakeLists.txt`.

## Architecture

- `mainwindow.cpp:9` — config file hardcoded to `"sensors.json"` (relative to cwd).
- `Sensor` struct (`sensor.h`) holds `name`/`ip`/`port`. `SensorConfigManager` serializes to/from JSON with key `"sensors"` as a JSON array of objects.
- `sensor.cpp` defines `Sensor::Sensor() {}` but the struct declares no constructor — orphaned dead code.

## Tests / CI / Lint

None. No test framework, no CI workflows, no lint config.
