/**
 * @file MultithreadedTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: December 29, 2026
 *
 * @brief Verifies memory manager does not corrupt memory in multithreaded environments.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#define PGN_MEMORY_MANAGER_MEM_POLICY pmm::MemPolicy::Internal
#include "MemoryManagerTestSetup.h"

#include <atomic>
#include <latch>
#include <thread>
#include <vector>


namespace
{
    using namespace pmm;

    /// Base test fixture memory manager's multithreaded tests.
    /// @tparam TestMatrix <AllocatorSpec x MemoryPolicy> Test matrix. See @ref test::AllocatorSpecTestMatrix
    template <typename TestMatrix>
    class MemoryManagerMTTests: public testing::Test
    {
    public:
        static constexpr size_t MANAGER_SIZE   = 100_MB;
        static constexpr size_t THREAD_COUNT   = 8;
        static constexpr size_t ITERATIONS     = 12500;
        static constexpr size_t ALLOCATOR_SIZE = 1_KB;
        static constexpr size_t BLOCK_SIZE     = 256;
        [[maybe_unused]] uint8_t* memory       = new uint8_t[MANAGER_SIZE];

        using AllocatorSpec = TestMatrix::AllocatorSpecType;
        using ManagerType   = MemoryManager<TelPolicy::Enabled, TestMatrix::CURRENT_MEMORY_POLICY>;

        /// Get the manager instance
        auto& manager() { return _manager.value(); }

        ~MemoryManagerMTTests() override { delete[] memory; }

    protected:
        void SetUp() override
        {
            if constexpr (TestMatrix::CURRENT_MEMORY_POLICY == MemPolicy::Internal)
            {
                _manager.emplace(MANAGER_SIZE);
            }
            else
            {
                _manager.emplace(memory, MANAGER_SIZE);
            }
        }

    private:
        std::optional<ManagerType> _manager;
    };


    /// Test fixture memory manager's multithreaded tests, scoped to variable-size allocators.
    /// @tparam TestMatrix <AllocatorSpec x MemoryPolicy> Test matrix. See @ref test::AllocatorSpecTestMatrix
    template <typename TestMatrix>
    class MemoryManagerVariableSizeAllocatorMTTests: public MemoryManagerMTTests<TestMatrix>
    {
    public:
        using AllocatorSpec = TestMatrix::AllocatorSpecType;

        /// Pass through function for AllocatorSpec::create
        auto create(size_t size) { return AllocatorSpec::create(this->manager(), size); }
    };


    /// Test fixture memory manager's multithreaded tests, scoped to pool allocators.
    /// @tparam TestMatrix <AllocatorSpec x MemoryPolicy> Test matrix. See @ref test::AllocatorSpecTestMatrix
    template <typename TestMatrix>
    class MemoryManagerBlockAllocatorMTTests: public MemoryManagerMTTests<TestMatrix>
    {
    public:
        static constexpr size_t CHUNK_SIZE      = 128;
        static constexpr size_t CHUNK_COUNT     = 7;
        static constexpr size_t CHUNK_ALIGNMENT = alignof(void*);

        using AllocatorSpec = TestMatrix::AllocatorSpecType;

        /// Pass through function for AllocatorSpec::create
        auto create(size_t chunkCount = CHUNK_COUNT, size_t chunkSize = CHUNK_SIZE,
                    size_t chunkAlignment = CHUNK_ALIGNMENT)
        { return AllocatorSpec::create(this->manager(), chunkCount, chunkSize, chunkAlignment); }
    };
} // namespace

TYPED_TEST_SUITE(MemoryManagerVariableSizeAllocatorMTTests, pmm::test::MemoryManagerVariableSizeAllocatorTestMatrix,
                 pmm::test::AllocatorSpecTestMatrixNameGenerator);

TYPED_TEST_SUITE(MemoryManagerBlockAllocatorMTTests, pmm::test::MemoryManagerBlockAllocatorTestMatrix,
                 pmm::test::AllocatorSpecTestMatrixNameGenerator);



/// +---------------------------------------------------------------------------------------+
/// |                             LINEAR ALLOCATOR TESTS                                    |
/// +---------------------------------------------------------------------------------------+

TYPED_TEST(MemoryManagerVariableSizeAllocatorMTTests, CanBeCreatedInMTEnvironment)
{
    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(this->THREAD_COUNT);

    std::vector<std::jthread> threads;
    threads.reserve(this->THREAD_COUNT);
    std::atomic<size_t> numSuccessfulAllocations{ 0 };

    for (size_t threadIdx = 0; threadIdx < this->THREAD_COUNT; ++threadIdx)
    {
        threads.emplace_back([&] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < this->ITERATIONS; ++iteration)
            {
                // Create an allocator and make an allocation.
                // If the allocation is not a nullptr, increment the successful allocation counter.
                if (auto allocator = this->create(this->ALLOCATOR_SIZE); allocator.malloc(this->BLOCK_SIZE) != nullptr)
                {
                    ++numSuccessfulAllocations;
                }
            }
        });
    }

    // JThreads automatically join on clear due to RAII
    threads.clear();

    // Number of successful allocations must match threads * iterations
    EXPECT_EQ(numSuccessfulAllocations, this->THREAD_COUNT * this->ITERATIONS);
}


TYPED_TEST(MemoryManagerVariableSizeAllocatorMTTests, CanBeFreedInAnMTEnvironment)
{
    // For testing free functions
    // Allocation near memory manager capacity
    // Free in an MT environment
    // Try to allocation a very large block allocator
    constexpr auto maxAllocators{ this->THREAD_COUNT * this->ITERATIONS };
    // Create a vector of arenas
    std::vector<typename TypeParam::AllocatorSpecType::AllocatorType> allocators;
    allocators.reserve(maxAllocators);
    for (size_t i = 0; i < maxAllocators; ++i)
    {
        allocators.emplace_back(this->create(this->ALLOCATOR_SIZE));
    }

    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(this->THREAD_COUNT);
    std::vector<std::jthread> threads;
    threads.reserve(this->THREAD_COUNT);


    for (size_t threadIdx = 0; threadIdx < this->THREAD_COUNT; ++threadIdx)
    {
        // NOTE: Thread index must be passed into the capture by value
        threads.emplace_back([&, threadIdx] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < this->ITERATIONS; ++iteration)
            {
                const auto offsetIdx = threadIdx * this->ITERATIONS + iteration;
                this->manager().free(allocators[offsetIdx]);
            }
        });
    }

    // JThreads automatically join on clear due to RAII
    threads.clear();

    // Create a large allocator(90% of memory manager capacity)
    auto largeAllocator = this->manager().createLocalArena(static_cast<size_t>(this->MANAGER_SIZE * 0.97));
    // Memory  allocated must not be null
    EXPECT_NE(nullptr, largeAllocator.malloc(this->BLOCK_SIZE));
}


TYPED_TEST(MemoryManagerVariableSizeAllocatorMTTests, CanBeResizedInAnMTEnvironment)
{
    // For testing resize function
    // We can allocate a lot of blocks of memory, resize them and allocate
    // a greater than previous allocator's max size
    constexpr auto oldSize   = this->BLOCK_SIZE;
    constexpr auto newSize   = this->ALLOCATOR_SIZE;
    constexpr auto blockSize = this->BLOCK_SIZE * 2;
    constexpr auto maxAllocators{ this->THREAD_COUNT * this->ITERATIONS };

    // Create a vector of allocators
    std::vector<typename TypeParam::AllocatorSpecType::AllocatorType> allocators;
    allocators.reserve(maxAllocators);
    for (size_t i = 0; i < maxAllocators; ++i)
    {
        allocators.emplace_back(this->create(oldSize));
    }

    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(this->THREAD_COUNT);
    std::atomic<size_t> numSuccessfulResizes{ 0 };
    std::vector<std::jthread> threads;
    threads.reserve(this->THREAD_COUNT);


    for (size_t threadIdx = 0; threadIdx < this->THREAD_COUNT; ++threadIdx)
    {
        // NOTE: Thread index must be passed into the capture by value
        threads.emplace_back([&, threadIdx] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < this->ITERATIONS; ++iteration)
            {
                const auto allocatorIdx = threadIdx * this->ITERATIONS + iteration;
                const auto resizeResult = this->manager().resize(allocators[allocatorIdx], newSize);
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
/// |                               BLOCK ALLOCATOR TESTS                                   |
/// +---------------------------------------------------------------------------------------+

TYPED_TEST(MemoryManagerBlockAllocatorMTTests, CanBeCreatedInMTEnvironment)
{
    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(this->THREAD_COUNT);

    std::vector<std::jthread> threads;
    threads.reserve(this->THREAD_COUNT);
    std::atomic<size_t> numSuccessfulAllocations{ 0 };

    for (size_t threadIdx = 0; threadIdx < this->THREAD_COUNT; ++threadIdx)
    {
        threads.emplace_back([&] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < this->ITERATIONS; ++iteration)
            {
                // Create an allocator and make an allocation.
                // If the allocation is not a nullptr, increment the successful allocation counter.
                if (auto allocator = this->create(); allocator.malloc() != nullptr)
                {
                    ++numSuccessfulAllocations;
                }
            }
        });
    }

    // JThreads automatically join on clear due to RAII
    threads.clear();

    // Number of successful allocations must match threads * iterations
    EXPECT_EQ(numSuccessfulAllocations, this->THREAD_COUNT * this->ITERATIONS);
}


TYPED_TEST(MemoryManagerBlockAllocatorMTTests, CanBeFreedInAnMTEnvironment)
{
    // For testing free functions
    // Allocation near memory manager capacity
    // Free in an MT environment
    // Try to allocation a very large block allocator
    constexpr auto maxAllocators{ this->THREAD_COUNT * this->ITERATIONS };
    // Create a vector of arenas
    std::vector<typename TypeParam::AllocatorSpecType::AllocatorType> allocators;
    allocators.reserve(maxAllocators);
    for (size_t i = 0; i < maxAllocators; ++i)
    {
        allocators.emplace_back(this->create());
    }

    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(this->THREAD_COUNT);
    std::vector<std::jthread> threads;
    threads.reserve(this->THREAD_COUNT);


    for (size_t threadIdx = 0; threadIdx < this->THREAD_COUNT; ++threadIdx)
    {
        // NOTE: Thread index must be passed into the capture by value
        threads.emplace_back([&, threadIdx] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < this->ITERATIONS; ++iteration)
            {
                const auto offsetIdx = threadIdx * this->ITERATIONS + iteration;
                this->manager().free(allocators[offsetIdx]);
            }
        });
    }

    // JThreads automatically join on clear due to RAII
    threads.clear();

    // Create a large allocator(90% of memory manager capacity)
    auto largeAllocator = this->manager().createLocalArena(static_cast<size_t>(this->MANAGER_SIZE * 0.97));
    // Memory  allocated must not be null
    EXPECT_NE(nullptr, largeAllocator.malloc(this->BLOCK_SIZE));
}


TYPED_TEST(MemoryManagerBlockAllocatorMTTests, CanBeResizedInAnMTEnvironment)
{
    // For testing resize function
    // We can allocate a lot of blocks of memory, resize them and allocate
    // a greater than previous allocator's max size
    constexpr auto oldCount = this->CHUNK_COUNT / 2;
    constexpr auto newCount = this->CHUNK_COUNT;
    constexpr auto oldSize  = this->CHUNK_SIZE / 2;
    constexpr auto newSize  = this->CHUNK_SIZE;
    constexpr auto maxAllocators{ this->THREAD_COUNT * this->ITERATIONS };

    // Create a vector of allocators
    std::vector<typename TypeParam::AllocatorSpecType::AllocatorType> allocators;
    allocators.reserve(maxAllocators);
    for (size_t i = 0; i < maxAllocators; ++i)
    {
        allocators.emplace_back(this->create(oldCount, oldSize));
    }

    // Use a latch to hold all threads until everyone is ready
    std::latch startLatch(this->THREAD_COUNT);
    std::atomic<size_t> numSuccessfulResizes{ 0 };
    std::vector<std::jthread> threads;
    threads.reserve(this->THREAD_COUNT);


    for (size_t threadIdx = 0; threadIdx < this->THREAD_COUNT; ++threadIdx)
    {
        // NOTE: Thread index must be passed into the capture by value
        threads.emplace_back([&, threadIdx] {
            startLatch.arrive_and_wait();
            for (size_t iteration = 0; iteration < this->ITERATIONS; ++iteration)
            {
                const auto allocatorIdx = threadIdx * this->ITERATIONS + iteration;
                const auto resizeResult = this->manager().resize(allocators[allocatorIdx], newCount, newSize);
                if (resizeResult && allocators[allocatorIdx].malloc())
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
