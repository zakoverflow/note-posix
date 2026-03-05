/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <catch2/catch_test_macros.hpp>

extern "C" {
#include "hooks/hooks.h"
}

TEST_CASE("note_debug_print returns 1 for a valid string", "[print]") {
    size_t ret = note_debug_print("test output\n");
    REQUIRE(ret == 1);
}

TEST_CASE("note_debug_print returns 0 for a null pointer", "[print]") {
    size_t ret = note_debug_print(nullptr);
    REQUIRE(ret == 0);
}

TEST_CASE("note_debug_print handles an empty string", "[print]") {
    size_t ret = note_debug_print("");
    /* fputs("") returns non-negative on success */
    REQUIRE(ret == 1);
}
