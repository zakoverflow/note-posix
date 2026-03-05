cmake_minimum_required(VERSION 3.20)

project(NotePosixTests)

include(FetchContent)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED True)

message(STATUS "Downloading Catch2...")
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.3.0
)
FetchContent_MakeAvailable(Catch2)

list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)

set(NOTE_C_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../note-c)

set(TEST_TARGETS "")

macro(add_posix_test TEST_NAME)
    add_executable(
        ${TEST_NAME}
        ${CMAKE_CURRENT_SOURCE_DIR}/src/${TEST_NAME}.cpp
    )
    target_include_directories(${TEST_NAME}
        PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../notecard
        PRIVATE ${NOTE_C_DIR}
    )
    target_link_libraries(${TEST_NAME}
        PRIVATE note_posix
        PRIVATE Catch2::Catch2WithMain
    )
    target_compile_options(${TEST_NAME}
        PRIVATE -Wall
        PRIVATE -Wextra
    )
    list(APPEND TEST_TARGETS ${TEST_NAME})
    catch_discover_tests(${TEST_NAME})
endmacro()

add_posix_test(posix_mem_test)
add_posix_test(posix_mutex_test)
add_posix_test(posix_time_test)
add_posix_test(posix_print_test)

if(NOTE_POSIX_COVERAGE)
    find_program(LCOV lcov REQUIRED)
    message(STATUS "Found lcov: ${LCOV}")

    set(NOTE_POSIX_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/..)

    target_compile_options(note_posix PUBLIC --coverage -g -O0)
    target_link_libraries(note_posix gcov)

    add_custom_target(
        coverage
        COMMAND mkdir -p coverage
        COMMAND lcov --zerocounters --directory ${NOTE_POSIX_SRC_DIR}
        COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    )
    add_custom_command(
        TARGET coverage POST_BUILD
        COMMAND lcov --capture --no-external --directory ${NOTE_POSIX_SRC_DIR}
                --rc branch_coverage=1
                --exclude '*/test/*'
                --exclude '*/build/_deps/*'
                --output-file lcov.info
        COMMAND lcov --summary --rc branch_coverage=1 lcov.info
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/coverage
    )
    add_dependencies(coverage ${TEST_TARGETS})
    set_property(
        DIRECTORY APPEND PROPERTY ADDITIONAL_MAKE_CLEAN_FILES
        ${CMAKE_CURRENT_BINARY_DIR}/coverage
    )
endif()
