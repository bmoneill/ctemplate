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
# The macro is named after your library (MYLIB_VERSION for "mylib")
string(MAKE_C_IDENTIFIER "${LIBRARY_NAME}" VERSION_PREFIX)
string(TOUPPER "${VERSION_PREFIX}" VERSION_PREFIX)
set(VERSION_STRING "${PROJECT_VERSION}")
if(GIT_COMMIT_HASH)
  set(VERSION_STRING "${VERSION_STRING}+${GIT_COMMIT_HASH}")
endif()
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -D${VERSION_PREFIX}_VERSION='\"${VERSION_STRING}\"'")

# C standard
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -std=c99 -D_DEFAULT_SOURCE -D_BSD_SOURCE -D_XOPEN_SOURCE=700 -D_FILE_OFFSET_BITS=64")

# Warnings
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wpedantic -Werror")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-unused-parameter -Wno-unused-function -Wno-unused-variable -Wno-missing-field-initializers")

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
