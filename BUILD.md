# Building the Game

This project has been modernized to use **C++20** and **CMake** for cross-platform builds.

## Requirements

- C++20 compatible compiler (GCC 10+, Clang 10+, MSVC 2019+)
- CMake 3.16 or higher
- SFML 2.5+ (optional - bundled version is included)

## Modern C++20 Features Used

This project has been updated with the following modern C++ practices:

- **C++20 Standard**: Full C++20 compliance enabled
- **`#pragma once`**: Replaced traditional include guards
- **`constexpr`**: Constants marked with `constexpr` for compile-time evaluation
- **Explicit namespacing**: Removed `using namespace` declarations for clarity
- **`nullptr`**: Using `nullptr` instead of `NULL`
- **`const` correctness**: Added `const` qualifiers where appropriate
- **Modern type casts**: Using `static_cast<>` instead of C-style casts
- **Float literals**: All floating-point literals marked with `f` suffix
- **Cross-platform paths**: Fixed SFML includes from backslash to forward slash

## Building on Linux/macOS

```bash
# Create build directory
mkdir build
cd build

# Configure
cmake ..

# Build
cmake --build .

# Run
./bin/Game
```

## Building on Windows

### Using Visual Studio

```bash
# Create build directory
mkdir build
cd build

# Generate Visual Studio project
cmake .. -G "Visual Studio 16 2019"

# Build (or open Game.sln in Visual Studio)
cmake --build . --config Release
```

### Using Command Line

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

## Build Options

The CMake build system will:
1. Try to find system-installed SFML 2.5+
2. Fall back to the bundled SFML 2.3.2 if not found
3. Automatically copy DLLs and resources to the build directory (Windows)

## Clean Build

```bash
# Remove build directory
rm -rf build

# Start fresh
mkdir build
cd build
cmake ..
cmake --build .
```

## Troubleshooting

**SFML not found**: The project includes SFML 2.3.2. If CMake can't find it, ensure the SFML-2.3.2 directory exists in the project root.

**C++20 compiler errors**: Ensure your compiler supports C++20. Update to:
- GCC 10 or later
- Clang 10 or later
- Visual Studio 2019 or later

## Development

### Compiler Warnings

The build system enables comprehensive warnings:
- MSVC: `/W4`
- GCC/Clang: `-Wall -Wextra -Wpedantic`

### Output Directory

Compiled binaries are placed in `build/bin/`
