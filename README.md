# ctemplate: A C library template repository

[![CI](https://github.com/bmoneill/ctemplate/actions/workflows/ci.yml/badge.svg)](https://github.com/bmoneill/ctemplate/actions/workflows/ci.yml)
[![Docs](https://github.com/bmoneill/ctemplate/actions/workflows/docs.yml/badge.svg)](https://github.com/bmoneill/ctemplate/actions/workflows/docs.yml)
[![Linting](https://github.com/bmoneill/ctemplate/actions/workflows/linting.yml/badge.svg)](https://github.com/bmoneill/ctemplate/actions/workflows/linting.yml)

This is a template repository for C libraries. It should work on any Unix-like
operating system (Linux, macOS, \*BSD...). It provides a basic structure and
build system to help you get started with your C library project. This project
is aimed towards beginner C programmers who want to focus on learning the language
without worrying about setting up a build system or testing framework.

## Table of Contents

- [Features](#features)
- [Requirements](#requirements)
- [Getting Started](#getting-started)
  - [Files to Edit](#files-to-edit)
- [Building Your Library](#building-your-library)
  - [Build Options](#build-options)
- [Creating Tests](#creating-tests)
- [Running Tests](#running-tests)
- [Building Docs](#building-docs)
- [Workflow Status Badges](#workflow-status-badges)
- [Further Reading](#further-reading)
  - [Resources for Learning C](#resources-for-learning-c)
- [License](#license)

## Features

- A simple and clean directory structure
- Simple, easily extensible CMake build system
- Support for building static and shared libraries
- Support for building and running tests using CTest and Unity
- Support for building web documentation using Doxygen
- CI, linting, and GitHub Pages docs generation via GitHub Actions

## Requirements

- [CMake](https://cmake.org/) 3.20 or newer
- A C compiler, such as GCC or Clang
- Make, or another build tool that CMake supports
- Git, to download this repository and the Unity submodule
- [Ruby](https://www.ruby-lang.org/), to build the tests (not needed if you pass
  `-DTEST=OFF` to CMake)

## Getting Started

To get started with this template, simply clone the repository,
initialize the Unity submodule, remove the example source/test/tool files, set
your library name and version, and start adding your own source files and tests.

You can do all this with the following commands:

```bash
git clone https://github.com/bmoneill/ctemplate
cd ctemplate
git submodule init
git submodule update
rm -f src/mylib.c src/mylib.h test/test_mylib.c tools/mytool.c docs/man/man3/mylib_add.3
nano CMakeLists.txt # Set LIBRARY_NAME and LIBRARY_VERSION near the top

# Add your own source files and tests now!
```

Add your source files to the `src/` directory, your test files to the `test/`
directory, and source files for any binaries in `tools/`. The CMake build system
will automatically find and build everything for you. It builds an empty library
until you add your first source file.

CMake also writes the library version into a header for you, and installs it with
your other headers. Both names come from your library's name, so for `mylib` you
include `mylib_version.h` and use the `MYLIB_VERSION` macro.

### Files to Edit

When you make this template your own, edit these files:

- `CMakeLists.txt`: set `LIBRARY_NAME` and `LIBRARY_VERSION`.
- `Doxyfile`: set `PROJECT_NAME` and `PROJECT_BRIEF`.
- `README.md`: replace the title, description, badge URLs and license
  links with your own.
- `LICENSE`: replace it if you want to use a different license.

## Building Your Library

To build your library, simply run the following commands in the root directory
of the project:

```bash
cmake -S . -B build
cmake --build build
```

### Build Options

You can disable building tests and tools by passing the appropriate options to CMake:

```bash
cmake -S . -B build -DTEST=OFF -DTOOLS=OFF
```

## Creating Tests

To create tests for your library, add test source files to the `test/` directory.
Each test file should include the Unity header and define test functions using
the Unity macros. For example:

```c
#include "unity.h"
#include "mylib.h"
void setUp(void) {
    // This is run before EACH TEST
}

void tearDown(void) {
    // This is run after EACH TEST
}

void test_MyFunction_Should_Return_ExpectedValue(void) {
    // ARRANGE
    // Set up any necessary variables, inputs, and expected outputs for the test.
    int input = 5; // Passing this into the function
    int expected = 25; // Expected return value

    // ACT
    // Store the result of the function in a variable so we can compare it to
    // the expected value.
    int result = MyFunction(input);

    // ASSERT
    // Expected always comes first, then the actual result from the function.
    TEST_ASSERT_EQUAL_INT(expected, result);
}
```

Test files should be named with the pattern `test_*.c` and will be automatically
included in the test build. You can run the tests using CTest as described in
the next section.

## Running Tests

To run the tests, first build the project with tests enabled (the default), and
then run:

```bash
# Replace YOUR_BUILD_DIR with the actual build directory you used in the
# previous step (probably 'build')
ctest --test-dir YOUR_BUILD_DIR
```

To get code coverage, build with the `ENABLE_COVERAGE` option turned on (it is off
by default). Run the tests first, since coverage is recorded while they run:

```bash
cmake -S . -B build -DENABLE_COVERAGE=ON
cmake --build build
ctest --test-dir build
ctest --test-dir build -T coverage # Get code coverage
```

The results leave out Unity and your test files, so they only measure your own code.

## Building Docs

To generate documentation using Doxygen, first make sure you have Doxygen installed,
then run the following command in the root directory of the project:

```bash
doxygen Doxyfile
```

Check the first line of the Doxygen configuration file to see how to set the project
name and description. The generated documentation will be in the `docs/html/` directory.
Check out the sample source file to see how to use Doxygen docstrings in your code.

Man pages go in `docs/man/`, in a directory for each section (`man1/` for programs,
`man3/` for library functions, and so on). They are installed along with your
library when you run `cmake --install build`. See `docs/man/man3/mylib_add.3` for
an example, and delete it when you remove the other example files.

## Workflow Status Badges

The badges at the top of this README show the status of the CI, documentation build,
and linting workflows. When using this template for your own project, make sure
to update the badge URLs to point to your own repository.

## Further Reading

Below is documentation for the tools used in this repository.

- [CMake Documentation](https://cmake.org/documentation/)
- [Unity Test Framework](https://github.com/ThrowTheSwitch/Unity)
- [Doxygen Documentation](https://www.doxygen.nl/manual/index.html)

### Resources for Learning C

- [C Programming Language: 2nd Edition](https://www.amazon.com/dp/0131103628). Seriously.
  Read this book if you can get your hands on it. Some things are a bit outdated,
  but C really hasn't changed _that_ much since it was first standardized. Great
  for a hands-on learning experience.
- [Beej's Guide to C Programming](https://beej.us/guide/bgc/html/split/). A more
  modern, very extensive but still reader-friendly guide.
- [A Tutorial on Pointers and Arrays in C](https://github.com/jflaherty/ptrtut13/blob/master/md/pointers.md).
  This tutorial focuses mainly on pointers, which is something a lot of
  beginners struggle to understand.

## License

All text, code, and documentation in this repository, besides the Unity
submodule and [CodeCoverage.cmake](https://github.com/bmoneill/ctemplate/blob/main/CMakeModules/CodeCoverage.cmake),
is released under the CC0 1.0 Universal License. See the
[LICENSE](https://github.com/bmoneill/ctemplate/blob/main/LICENSE) file for details.
The Unity submodule is licensed under the MIT License (see
[external/Unity/LICENSE.txt](https://github.com/ThrowTheSwitch/Unity/blob/master/LICENSE.txt)),
and the CodeCoverage.cmake file is licensed under the BSD 3-Clause License (see
[CMakeModules/CodeCoverage.cmake](https://github.com/bmoneill/ctemplate/blob/main/CMakeModules/CodeCoverage.cmake)).
