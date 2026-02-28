# Building the Library

## Requirements

- C++20 compatible compiler (GCC 10+, Clang 12+, MSVC 2019+)
- Meson build system
- Ninja build tool

## Quick Build

```bash
# Configure
meson setup build

# Build
ninja -C build

# Run tests (if available)
meson test -C build
```

## Build Options

### Build Types

```bash
# Debug build
meson setup build -Dbuildtype=debug

# Release build (optimized)
meson setup build -Dbuildtype=release
```

### Library Types

The build system creates both shared and static libraries by default:

- `libhtmlparser.so` - Shared library (Linux)
- `libhtmlparser.a` - Static library

## Installation

```bash
# Install libraries and headers
ninja -C build install
```

This installs:
- Libraries to `lib/`
- Headers to `include/htmlparser/`

## Using in Your Project

### Shared Library

```bash
# Compile
c++ -std=c++20 your_app.cpp -I/path/to/include -L/path/to/build -lhtmlparser -o your_app

# Run (Linux)
LD_LIBRARY_PATH=/path/to/build ./your_app
```

### Static Library

```bash
c++ -std=c++20 your_app.cpp /path/to/build/libhtmlparser_static.a -o your_app
```

### Header-Only Mode

For simple usage, you can include the implementation header directly:

```cpp
#include "html_parser.hpp"
```

## Troubleshooting

### Build Errors

If you encounter build errors:
1. Ensure C++20 is available: `c++ --version`
2. Clean and rebuild: `meson setup build --wipe`

### Linking Issues

- **Shared library not found**: Use `LD_LIBRARY_PATH` or install to system path
- **Static library linking**: Ensure all required system libraries are linked
