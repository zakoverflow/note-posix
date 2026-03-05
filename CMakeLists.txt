cmake_minimum_required(VERSION 3.20)
cmake_policy(SET CMP0095 NEW)

if("${CMAKE_BINARY_DIR}" STREQUAL "${CMAKE_SOURCE_DIR}")
    message(FATAL_ERROR "In-source builds are not allowed.
    Please create a build directory and use `cmake ..` inside it.
    NOTE: cmake will now create CMakeCache.txt and CMakeFiles/*.
          You must delete them, or cmake will refuse to work.")
endif()

project(note_posix
    VERSION 1.0.0
    DESCRIPTION "POSIX platform hooks and transport for the Blues Notecard"
    LANGUAGES C CXX
)

# Automatically ignore CMake build directory.
if(NOT EXISTS ${PROJECT_BINARY_DIR}/.gitignore)
    file(WRITE ${PROJECT_BINARY_DIR}/.gitignore "*")
endif()

option(NOTE_POSIX_BUILD_TESTS    "Build unit tests."  ON)
option(NOTE_POSIX_BUILD_EXAMPLES "Build examples."    ON)
option(NOTE_POSIX_COVERAGE       "Enable code coverage reporting." OFF)

find_package(Threads REQUIRED)

add_subdirectory(notecard)

if(NOTE_POSIX_BUILD_TESTS)
    if(NOTE_POSIX_COVERAGE)
        set(MEMORYCHECK_COMMAND_OPTIONS "--leak-check=full --error-exitcode=1")
    endif()
    include(CTest)
    enable_testing()
    add_subdirectory(test)
endif()

if(NOTE_POSIX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
