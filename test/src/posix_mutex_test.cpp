/**
 * Copyright (c) 2025 Blues Inc.
 *
 * MIT License. Use of this source code is governed by licenses granted
 * by the copyright holder including that found in the LICENSE file.
 */

#include <catch2/catch_test_macros.hpp>

#include <atomic>
#include <chrono>
#include <thread>

extern "C" {
#include "hooks/hooks.h"
}

TEST_CASE("note_lock and note_unlock do not deadlock", "[mutex]") {
    REQUIRE_NOTHROW(note_lock());
    REQUIRE_NOTHROW(note_unlock());
}

TEST_CASE("mutex provides mutual exclusion across threads", "[mutex]") {
    std::atomic<int> counter{0};
    bool race_detected = false;

    auto worker = [&]() {
        for (int i = 0; i < 500; i++) {
            note_lock();
            int val = counter.load(std::memory_order_relaxed);
            /* Yield to encourage preemption between read and write */
            std::this_thread::yield();
            counter.store(val + 1, std::memory_order_relaxed);
            note_unlock();
        }
    };

    std::thread t1(worker);
    std::thread t2(worker);
    t1.join();
    t2.join();

    /* If the mutex is working correctly, the counter should be exactly 1000 */
    REQUIRE(counter.load() == 1000);
}
