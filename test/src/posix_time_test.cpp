/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <thread>

extern "C" {
#include "hooks/hooks.h"
}

TEST_CASE("note_millis returns a positive uptime value", "[time]") {
    uint32_t ms = note_millis();
    REQUIRE(ms > 0);
}

TEST_CASE("note_millis is monotonically non-decreasing", "[time]") {
    uint32_t t1 = note_millis();
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    uint32_t t2 = note_millis();
    REQUIRE(t2 >= t1);
}

TEST_CASE("note_millis advances by approximately the right amount", "[time]") {
    uint32_t t1 = note_millis();
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    uint32_t t2 = note_millis();
    uint32_t elapsed = t2 - t1;
    REQUIRE(elapsed >= 40);   /* at least 40ms (some slack for slow systems) */
    REQUIRE(elapsed < 500);   /* sanity upper bound */
}

TEST_CASE("note_delay_ms waits at least the requested time", "[time]") {
    using clk = std::chrono::steady_clock;
    auto before = clk::now();
    note_delay_ms(50);
    auto after = clk::now();
    auto elapsed_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        after - before).count();
    REQUIRE(elapsed_ms >= 45);
    REQUIRE(elapsed_ms < 500);
}
