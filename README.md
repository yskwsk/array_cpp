# array_cpp

[![License](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](LICENSE)

A lightweight, header-only multidimensional array library implemented in C++17.

This repository provides two implementations with different element access interfaces.

## Implementations

| Directory | Access syntax | Implementation |
|---|---|---|
| `parentheses/` | `a(i, j, k)` | `operator()` |
| `brackets/` | `a[i][j][k]` | Chained `operator[]` |

Both implementations are designed to provide the same basic functionality while offering different element access interfaces.

## Features

- Support for one- to six-dimensional arrays
- Contiguous memory storage
- Row-major memory layout
- Zero-based indexing
- Automatic memory management using RAII
- Copy and move semantics
- Header-only implementation
- No external library dependencies

## Requirements

- C++17 or later
- GCC or Clang with C++17 support
- GNU Make (for building and running tests)

## Usage

Since `array_cpp` is a header-only library, no separate library compilation or linking is required.

Add the `include/` directory of the selected implementation to your compiler's include path.

### Parentheses-based access

```cpp
#include <array_cpp/array.hpp>

int main() {
    array::Array2D<double> a(10, 20, 0.0);

    a(1, 2) = 1.0;

    return 0;
}
```

Compile with:

```bash
g++ -std=c++17 -O2 -Iparentheses/include main.cpp -o main
```

### Brackets-based access

```cpp
#include <array_cpp/array.hpp>

int main() {
    array::Array2D<double> a(10, 20, 0.0);

    a[1][2] = 1.0;

    return 0;
}
```

Compile with:

```bash
g++ -std=c++17 -O2 -Ibrackets/include main.cpp -o main
```

Both implementations use the same header name and namespace. Select only one implementation for each project.

## Building and Running Tests

The test programs are built and executed using Make.

### Build all tests

From the repository root:

```bash
make
```

### Run all tests

```bash
make test
```

### Run individual tests

To test the parentheses-based implementation:

```bash
make test-parentheses
```

To test the brackets-based implementation:

```bash
make test-brackets
```

Each implementation can also be tested independently:

```bash
make -C parentheses test
make -C brackets test
```

### Specify a compiler

To use Clang instead of GCC:

```bash
make clean
make CXX=clang++ test
```

### Clean build files

To remove all generated build files:

```bash
make clean
```

To clean an individual implementation:

```bash
make -C parentheses clean
make -C brackets clean
```

## Project Structure

```text
array_cpp/
├── parentheses/
│   ├── include/
│   │   └── array_cpp/
│   │       └── array.hpp
│   ├── tests/
│   │   └── test_array.cpp
│   └── Makefile
│
├── brackets/
│   ├── include/
│   │   └── array_cpp/
│   │       └── array.hpp
│   ├── tests/
│   │   └── test_array.cpp
│   └── Makefile
│
├── Makefile
├── README.md
├── .gitignore
└── LICENSE
```

## License

This project is licensed under the Apache License, Version 2.0.

See the [LICENSE](LICENSE) file for details.
