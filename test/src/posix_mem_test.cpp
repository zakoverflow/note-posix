/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <catch2/catch_test_macros.hpp>

#include <cstdint>

extern "C" {
#include "hooks/hooks.h"
}

TEST_CASE("note_malloc returns non-null for a positive size", "[mem]") {
    void *ptr = note_malloc(64);
    REQUIRE(ptr != nullptr);
    note_free(ptr);
}

TEST_CASE("note_free handles nullptr gracefully", "[mem]") {
    REQUIRE_NOTHROW(note_free(nullptr));
}

TEST_CASE("note_malloc/free round trip preserves written data", "[mem]") {
    const size_t SIZE = 256;
    uint8_t *buf = static_cast<uint8_t *>(note_malloc(SIZE));
    REQUIRE(buf != nullptr);

    for (size_t i = 0; i < SIZE; i++) {
        buf[i] = static_cast<uint8_t>(i & 0xFF);
    }

    for (size_t i = 0; i < SIZE; i++) {
        REQUIRE(buf[i] == static_cast<uint8_t>(i & 0xFF));
    }

    note_free(buf);
}

TEST_CASE("note_malloc handles large allocations", "[mem]") {
    const size_t SIZE = 1024 * 1024; /* 1 MB */
    void *ptr = note_malloc(SIZE);
    REQUIRE(ptr != nullptr);
    note_free(ptr);
}
