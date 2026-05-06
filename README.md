# ctemplate: A C library template repository

This is a template repository for C libraries. It provides a basic structure and
build system to help you get started with your C library project.

## Features

- A simple and clean directory structure
- Simple, easily extensible CMake build system
- Support for building static and shared libraries
- Support for building and running tests using CTest and Unity
- Support for building web documentation using Doxygen
- CI and GitHub Pages docs generation via GitHub Actions

## Getting Started

To get started with this template, simply clone the repository,
initialize the Unity submodule, remove the example source/test files, and start
adding your own source files and tests.

You can do all this with the following commands:

```bash
git clone https://github.com/bmoneill/ctemplate
cd ctemplate
git submodule init
git submodule update
rm src/mylib.c src/mylib.h test/test_mylib.c tools/mytool.c
nano src/CMakeLists.txt # Change lines 4-6 to match your library name and version
# Add your own source files and tests now!
```

Add your source files to the `src/` directory, your test files to the `test/`
directory, and source files for any binaries in `tools/`. The CMake build system
will automatically find and build everything.

## Building Your Library

To build your library, simply run the following commands in the root directory
of the project:

```bash
cmake -S . -B build
cmake --build build
```

## Build Options

You can disable building tests and tools by passing the appropriate options to CMake:

```bash
cmake -S . -B build -DTEST=OFF -DTOOLS=OFF
```

## Running Tests

To run the tests, first build the project with tests enabled (the default), and
then run:

```bash
# Replace YOUR_BUILD_DIR with the actual build directory you used in the
# previous step (probably 'build')
ctest --test-dir YOUR_BUILD_DIR
ctest --test-dir YOUR_BUILD_DIR -T coverage # Get code coverage
```
