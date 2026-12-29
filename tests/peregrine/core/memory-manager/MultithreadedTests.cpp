/**
 * @file MultithreadedTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: December 29, 2026
 *
 * @brief Verifies memory manager does not corrupt memory in multithreaded environments.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "MemoryManagerTestSetup.h"

#include <atomic>
#include <latch>
#include <thread>
#include <vector>

// NOTE: Test assumes a memory manager size of 100MB and per allocator size of approximately 1_KB
//       which works out to around 12800 allocator creations, given 8 threads.
//       If any variables are updated in the fixture, these values must be considered updated.
//       Due to internal memory requirements, 12800 allocations are not possible.
static constexpr size_t THREAD_COUNT   = 8;
static constexpr size_t ITERATIONS     = 12500;
static constexpr size_t ALLOCATOR_SIZE = 1_KB;
static constexpr size_t BLOCK_SIZE     = 256; // Size of memory to allocate from the created allocator.


/// +---------------------------------------------------------------------------------------+
/// |                       INTERNAL MEMORY MANAGER TESTS                                   |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerTests, LocalArena_CanBeCreatedInMTEnvironment)
{
    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(THREAD_COUNT);

    std::vector<std::jthread> threads;
    threads.reserve(THREAD_COUNT);
    std::atomic<size_t> numSuccessfulAllocations{ 0 };

    for (size_t threadIdx = 0; threadIdx < THREAD_COUNT; ++threadIdx)
    {
        threads.emplace_back([&] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < ITERATIONS; ++iteration)
            {
                // Create an allocator and make an allocation.
                // If the allocation is not a nullptr, increment the successful allocation counter.
                if (auto allocator = manager.createLocalArena(ALLOCATOR_SIZE); allocator.malloc(BLOCK_SIZE) != nullptr)
                {
                    ++numSuccessfulAllocations;
                }
            }
        });
    }

    // JThreads automatically join on clear due to RAII
    threads.clear();

    // Number of successful allocations must match threads * iterations
    EXPECT_EQ(numSuccessfulAllocations, THREAD_COUNT * ITERATIONS);
}


TEST_F(InternalMemoryManagerTests, LocalArena_CanBeFreedInAnMTEnvironment)
{
    // For testing free functions
    // Allocation near memory manager capacity
    // Free in an MT environment
    // Try to allocation a very large block allocator
    constexpr auto maxAllocators{ THREAD_COUNT * ITERATIONS };
    // Create a vector of arenas
    std::vector<pmm::LocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled>> allocators;
    allocators.reserve(maxAllocators);
    for (size_t i = 0; i < maxAllocators; ++i)
    {
        allocators.emplace_back(manager.createLocalArena(ALLOCATOR_SIZE));
    }

    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(THREAD_COUNT);
    std::vector<std::jthread> threads;
    threads.reserve(THREAD_COUNT);


    for (size_t threadIdx = 0; threadIdx < THREAD_COUNT; ++threadIdx)
    {
        // NOTE: Thread index must be passed into the capture by value
        threads.emplace_back([&, threadIdx] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < ITERATIONS; ++iteration)
            {
                const auto offsetIdx = threadIdx * ITERATIONS + iteration;
                manager.free(allocators[offsetIdx]);
            }
        });
    }

    // JThreads automatically join on clear due to RAII
    threads.clear();

    // Create a large allocator(90% of memory manager capacity)
    auto largeAllocator = manager.createLocalArena(static_cast<size_t>(SIZE * 0.97));
    // Memory  allocated must not be null
    EXPECT_NE(nullptr, largeAllocator.malloc(BLOCK_SIZE));
}


TEST_F(InternalMemoryManagerTests, LocalArena_CanBeResizedInAnMTEnvironment)
{
    // For testing resize function
    // We can allocate a lot of blocks of memory, resize them and allocate
    // a greater than previous allocator's max size
    constexpr auto oldSize   = BLOCK_SIZE;
    constexpr auto newSize   = ALLOCATOR_SIZE;
    constexpr auto blockSize = BLOCK_SIZE * 2;
    constexpr auto maxAllocators{ THREAD_COUNT * ITERATIONS };

    // Create a vector of arenas
    std::vector<pmm::LocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled>> allocators;
    allocators.reserve(maxAllocators);
    for (size_t i = 0; i < maxAllocators; ++i)
    {
        allocators.emplace_back(manager.createLocalArena(oldSize));
    }

    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(THREAD_COUNT);
    std::atomic<size_t> numSuccessfulResizes{ 0 };
    std::vector<std::jthread> threads;
    threads.reserve(THREAD_COUNT);


    for (size_t threadIdx = 0; threadIdx < THREAD_COUNT; ++threadIdx)
    {
        // NOTE: Thread index must be passed into the capture by value
        threads.emplace_back([&, threadIdx] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < ITERATIONS; ++iteration)
            {
                const auto allocatorIdx = threadIdx * ITERATIONS + iteration;
                const auto resizeResult = manager.resize(allocators[allocatorIdx], newSize);
                if (resizeResult && allocators[allocatorIdx].malloc(blockSize))
                {
                    ++numSuccessfulResizes;
                }
            }
        });
    }

    // JThreads automatically join on clear due to RAII
    threads.clear();

    // All allocators must be successfully resized
    EXPECT_EQ(numSuccessfulResizes, maxAllocators);
}


/// +---------------------------------------------------------------------------------------+
/// |                       EXTERNAL MEMORY MANAGER TESTS                                   |
/// +---------------------------------------------------------------------------------------+
