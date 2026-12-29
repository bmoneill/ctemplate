cmake_minimum_required(VERSION 3.20)

# SET THIS TO YOUR LIBRARY NAME AND VERSION
set(LIBRARY_NAME "mylib")
set(LIBRARY_VERSION 0.0)

project("${LIBRARY_NAME}" VERSION ${LIBRARY_VERSION} LANGUAGES C)
include(CTest)

option(TEST "Enable tests" ON)
option(TOOLS "Build tools" ON)

execute_process(
    COMMAND git rev-parse --short HEAD
    WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
)

# Version
# The version header and macro are named after your library. For "mylib", they are
# mylib_version.h and MYLIB_VERSION
string(MAKE_C_IDENTIFIER "${LIBRARY_NAME}" VERSION_PREFIX)
string(TOUPPER "${VERSION_PREFIX}" VERSION_PREFIX)
set(VERSION_STRING "${PROJECT_VERSION}")
if(GIT_COMMIT_HASH)
  set(VERSION_STRING "${VERSION_STRING}+${GIT_COMMIT_HASH}")
endif()
set(VERSION_HEADER "${CMAKE_BINARY_DIR}/include/${LIBRARY_NAME}_version.h")
configure_file(CMakeModules/version.h.in "${VERSION_HEADER}" @ONLY)
include_directories("${CMAKE_BINARY_DIR}/include")

# C standard
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=c99 -D_DEFAULT_SOURCE -D_BSD_SOURCE -D_XOPEN_SOURCE=700 -D_FILE_OFFSET_BITS=64")

# Warnings
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic -Werror")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-unused-parameter -Wno-unused-function -Wno-unused-variable -Wno-missing-field-initializers")

# Code coverage
option(ENABLE_COVERAGE "Enable code coverage" OFF)
if(ENABLE_COVERAGE)
  add_compile_options(--coverage)
  add_link_options(--coverage)
  # Only report coverage for your own code, not for Unity or the tests
  file(WRITE ${CMAKE_BINARY_DIR}/CTestCustom.cmake
    [[list(APPEND CTEST_CUSTOM_COVERAGE_EXCLUDE "/external/Unity/" "/test/test_" "_runner[.]c$")]])
endif()

function(Build_Library)
  add_subdirectory(src)
  include_directories(src)
endfunction()

function(Build_Tools)
  add_subdirectory(tools)
endfunction()

function(Build_Tests)
  add_subdirectory(external)
  add_subdirectory(test)
endfunction()

Build_Library()
if(TOOLS)
  Build_Tools()
endif()
if(TEST)
  Build_Tests()
endif()

add_subdirectory(docs/man)
