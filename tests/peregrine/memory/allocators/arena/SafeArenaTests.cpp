/**
 * @file SafeArenaTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: August 11, 2026
 *
 * @brief Verify managed and unmanaged safe arena operation for edge cases like freeing a nullptr in release mode.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */




#ifndef ENABLE_PEREGRINE_DEATH_TESTS

    #include "Utils.h"

    #include <gtest/gtest.h>
    #include <peregrine/core/Constants.h>
    #include <peregrine/memory/allocators/Arena.h>

namespace
{
    /**************************************
     *            TEST SETUP              *
     **************************************/
    using namespace pgn::constants;

    /**
     * @brief Test fixture for managed safe @ref pgn::Arena.
     */
    class ManagedSafeArenaTests: public testing::Test
    {
    public:
        size_t arenaSize{ 2_KB };
        pgn::Arena<pgn::MemPolicy::Internal, pgn::TelPolicy::Enabled, pgn::SafeModePolicy::Safe> arena{ arenaSize };
    };


    /**
     * @brief Test fixture for managed safe @ref pgn::Arena.
     */
    class UnmanagedSafeArenaTests: public testing::Test
    {
    public:
        size_t arenaSize{ 2_KB };
        uint8_t* buffer = new uint8_t[arenaSize];
        pgn::Arena<pgn::MemPolicy::External, pgn::TelPolicy::Enabled, pgn::SafeModePolicy::Safe> arena{ buffer,
                                                                                                        arenaSize };

    protected:
        void TearDown() override { delete[] buffer; }
    };


} // namespace



/**************************************
 *           MANAGED ARENA            *
 **************************************/

TEST_F(ManagedSafeArenaTests, Malloc_AllocatingMemoryGreaterThanArenaSizeReturnsNullPtr)
{
    void* bytes = arena.malloc(arenaSize + 1);
    EXPECT_EQ(nullptr, bytes);
}


TEST_F(ManagedSafeArenaTests, Malloc_AllocatingInAFullArenaReturnsNullPtr)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.malloc(arenaSize - (alignof(void*) - 1));

    const auto data = arena.malloc(24);
    EXPECT_EQ(nullptr, data);
}


TEST_F(ManagedSafeArenaTests, Calloc_AllocatingMemoryGreaterThanArenaSizeReturnsNullPtr)
{
    void* bytes = arena.calloc(1, arenaSize + 1);
    EXPECT_EQ(nullptr, bytes);
}


TEST_F(ManagedSafeArenaTests, Calloc_AllocatingInAFullArenaReturnsNullPtr)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.calloc(1, arenaSize - (alignof(void*) - 1));

    const auto data = arena.calloc(1, 24);
    EXPECT_EQ(nullptr, data);
}


TEST_F(ManagedSafeArenaTests, Calloc_AllocatingACombinedSizeGreaterThanArenaSize)
{
    const auto data = arena.calloc(11, arenaSize / 10);
    EXPECT_EQ(nullptr, data);
}


TEST_F(ManagedSafeArenaTests, Alloc_AllocatingInAFullArenaReturnsNullPtr)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.malloc(arenaSize - (alignof(void*) - 1));

    const auto vec = arena.alloc<Vec4>(1.0f, 2.0f, 3.0f, 4.0f);
    EXPECT_EQ(nullptr, vec);
}


TEST_F(ManagedSafeArenaTests, AllocV_FullArenaReturnsEmptySpan)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.malloc(arenaSize - (alignof(void*) - 1));

    const auto vec = arena.allocV<Vec4>(2);

    EXPECT_EQ(nullptr, vec.data());
    EXPECT_EQ(0, vec.size());
}


TEST_F(ManagedSafeArenaTests, AllocV_ZeroCountReturnsEmptySpan)
{
    const auto vec = arena.allocV<Vec4>(0);

    EXPECT_EQ(nullptr, vec.data());
    EXPECT_EQ(0, vec.size());
}



TEST_F(ManagedSafeArenaTests, Resize_ZeroNewSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, 12, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, Resize_ZeroOldSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, 0, 12);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, Resize_ZeroAlignmentReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, 12, 24, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, Resize_LatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize                = 32;
    [[maybe_unused]] const auto nearFullSize     = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto latestAllocation = arena.malloc(firstAllocSize);

    [[maybe_unused]] const auto resize = arena.resize(latestAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, Resize_PriorToLatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize               = 32;
    [[maybe_unused]] const auto firstAllocation = arena.malloc(firstAllocSize);
    [[maybe_unused]] const auto nearFullSize    = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, ResizeFast_ZeroNewSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resizeFast(firstAllocation, 12, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, ResizeFast_ZeroOldSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resizeFast(firstAllocation, 0, 12);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, ResizeFast_ZeroAlignmentReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resizeFast(firstAllocation, 12, 24, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, ResizeFast_LatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize                = 32;
    [[maybe_unused]] const auto nearFullSize     = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto latestAllocation = arena.malloc(firstAllocSize);

    [[maybe_unused]] const auto resize = arena.resizeFast(latestAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}


TEST_F(ManagedSafeArenaTests, ResizeFast_PriorToLatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize               = 32;
    [[maybe_unused]] const auto firstAllocation = arena.malloc(firstAllocSize);
    [[maybe_unused]] const auto nearFullSize    = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto resize = arena.resizeFast(firstAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}



/**************************************
 *          UNMANAGED ARENA           *
 **************************************/

TEST_F(UnmanagedSafeArenaTests, Malloc_AllocatingMemoryGreaterThanArenaSizeReturnsNullPtr)
{
    void* bytes = arena.malloc(arenaSize + 1);
    EXPECT_EQ(nullptr, bytes);
}


TEST_F(UnmanagedSafeArenaTests, Malloc_AllocatingInAFullArenaReturnsNullPtr)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.malloc(arenaSize - (alignof(void*) - 1));

    const auto data = arena.malloc(24);
    EXPECT_EQ(nullptr, data);
}


TEST_F(UnmanagedSafeArenaTests, Calloc_AllocatingMemoryGreaterThanArenaSizeReturnsNullPtr)
{
    void* bytes = arena.calloc(1, arenaSize + 1);
    EXPECT_EQ(nullptr, bytes);
}


TEST_F(UnmanagedSafeArenaTests, Calloc_AllocatingInAFullArenaReturnsNullPtr)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.calloc(1, arenaSize - (alignof(void*) - 1));

    const auto data = arena.calloc(1, 24);
    EXPECT_EQ(nullptr, data);
}


TEST_F(UnmanagedSafeArenaTests, Calloc_AllocatingACombinedSizeGreaterThanArenaSize)
{
    const auto data = arena.calloc(11, arenaSize / 10);
    EXPECT_EQ(nullptr, data);
}


TEST_F(UnmanagedSafeArenaTests, Alloc_AllocatingInAFullArenaReturnsNullPtr)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.malloc(arenaSize - (alignof(void*) - 1));

    const auto vec = arena.alloc<Vec4>(1.0f, 2.0f, 3.0f, 4.0f);
    EXPECT_EQ(nullptr, vec);
}


TEST_F(UnmanagedSafeArenaTests, AllocV_FullArenaReturnsEmptySpan)
{
    // Use the full capacity
    [[maybe_unused]] const auto fullSize = arena.malloc(arenaSize - (alignof(void*) - 1));

    const auto vec = arena.allocV<Vec4>(2);

    EXPECT_EQ(nullptr, vec.data());
    EXPECT_EQ(0, vec.size());
}


TEST_F(UnmanagedSafeArenaTests, AllocV_ZeroCountReturnsEmptySpan)
{
    const auto vec = arena.allocV<Vec4>(0);

    EXPECT_EQ(nullptr, vec.data());
    EXPECT_EQ(0, vec.size());
}


TEST_F(UnmanagedSafeArenaTests, Resize_ZeroNewSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, 12, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, Resize_ZeroOldSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, 0, 12);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, Resize_ZeroAlignmentReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, 12, 24, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, Resize_LatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize                = 32;
    [[maybe_unused]] const auto nearFullSize     = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto latestAllocation = arena.malloc(firstAllocSize);

    [[maybe_unused]] const auto resize = arena.resize(latestAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, Resize_PriorToLatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize               = 32;
    [[maybe_unused]] const auto firstAllocation = arena.malloc(firstAllocSize);
    [[maybe_unused]] const auto nearFullSize    = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto resize          = arena.resize(firstAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, ResizeFast_ZeroNewSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resizeFast(firstAllocation, 12, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, ResizeFast_ZeroOldSizeReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resizeFast(firstAllocation, 0, 12);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, ResizeFast_ZeroAlignmentReturnsNullptr)
{
    // Use the full capacity
    [[maybe_unused]] const auto firstAllocation = arena.malloc(12);
    [[maybe_unused]] const auto resize          = arena.resizeFast(firstAllocation, 12, 24, 0);

    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, ResizeFast_LatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize                = 32;
    [[maybe_unused]] const auto nearFullSize     = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto latestAllocation = arena.malloc(firstAllocSize);

    [[maybe_unused]] const auto resize = arena.resizeFast(latestAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}


TEST_F(UnmanagedSafeArenaTests, ResizeFast_PriorToLatestsAllocation_FullArenaReturnsNullptr)
{
    // Use the full capacity
    constexpr auto firstAllocSize               = 32;
    [[maybe_unused]] const auto firstAllocation = arena.malloc(firstAllocSize);
    [[maybe_unused]] const auto nearFullSize    = arena.malloc(arenaSize - (firstAllocSize + alignof(void*) + 1));
    [[maybe_unused]] const auto resize = arena.resizeFast(firstAllocation, firstAllocSize, firstAllocSize + 120);
    EXPECT_EQ(nullptr, resize);
}

#endif
