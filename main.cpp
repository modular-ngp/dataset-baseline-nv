#include <atomic>
#include <cassert>
#include <chrono>
#include <future>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

import threadpool;
int main() {
    ThreadPool pool{4};

    constexpr int kTaskCount = 1000;
    std::atomic<int> counter{0};

    std::vector<std::future<void>> futures;
    futures.reserve(kTaskCount);

    for (int i = 0; i < kTaskCount; ++i) {
        futures.emplace_back(pool.enqueue([&counter] { counter.fetch_add(1, std::memory_order_relaxed); }));
    }

    for (auto& fut : futures) {
        fut.get();
    }

    pool.wait_idle();

    [[maybe_unused]] const int final_count = counter.load(std::memory_order_relaxed);

    assert(final_count == kTaskCount);
    return 0;
}
