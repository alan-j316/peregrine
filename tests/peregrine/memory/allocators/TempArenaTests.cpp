/**
 * @file TempArenaTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: 2026
 *
 * @brief Verify @ref pgn::TempArena logic.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include "Utils.h"

#include <gtest/gtest.h>
#include <peregrine/memory/allocators/Arena.h>
#include <peregrine/memory/allocators/TempArena.h>




namespace
{
    /**************************************
     *                                    *
     *            TEST SETUP              *
     *                                    *
     **************************************/
    class TempArenaTests: public testing::Test
    {
    protected:
        size_t _arenaSize    = 2048;
        pgn::Arena<>* _arena = nullptr;

        void SetUp() override { _arena = new pgn::Arena(_arenaSize); }
    };
} // namespace



/**************************************
 *                                    *
 *           RUNTIME TESTS            *
 *                                    *
 **************************************/

/**
 * @brief Verify that temporary arena stores the internal state of the arena.
 */
TEST_F(TempArenaTests, SnapshotsArenaStateOnConstructor)
{
    constexpr auto firstAllocSize = 256, secondAllocSize = 128;

    // Allocate some memory in arena
    static_cast<void>(this->_arena->malloc(firstAllocSize));
    static_cast<void>(this->_arena->malloc(secondAllocSize));

    auto tArena = pgn::TempArena<>(this->_arena);
    EXPECT_EQ(firstAllocSize + secondAllocSize, tArena.currentOffset);
    EXPECT_EQ(firstAllocSize, tArena.prevOffset);
}


/**
 * @brief Verify that when a temporary arena goes out of scope, it "releases" any memory held.
 */
TEST_F(TempArenaTests, ArenaStateIsRestoredAfterTempArenaDeallocation)
{
    constexpr auto tArenaAllocSize = 256, alignment = 8;

    // Since we cannot access arena's internal pointer, we only way to ensure that the memory is freed
    // is to allocate some bytes close to the arena capacity and ensuring it doesn't return a nullptr
    {
        auto tArena = pgn::TempArena(this->_arena);
        static_cast<void>(tArena.targetArena->malloc(tArenaAllocSize));
    }

    // Subtracting 8 bytes of alignment just in case alignment results out-of-memory for arena
    void* memory = this->_arena->malloc(this->_arenaSize - alignment);

    EXPECT_NE(nullptr, memory);
}


/**
 * @brief Verify that freeing one temporary arena among multiple one restored the arena state.
 */
TEST_F(TempArenaTests, RewindsStateFreeingMemoryHeldByTempArena)
{
    constexpr auto firstTArenaAllocSize = 256, secondTArenaAllocSize = 512, alignment = 8;

    // Since we cannot access arena's internal pointer, we only way to ensure that the memory is freed
    // is to allocate some bytes close to the arena capacity and ensuring it doesn't return a nullptr
    {
        auto tArena1 = pgn::TempArena(this->_arena);
        static_cast<void>(tArena1.targetArena->malloc(firstTArenaAllocSize));
        {
            auto tArena2 = pgn::TempArena(this->_arena);
            static_cast<void>(tArena2.targetArena->malloc(secondTArenaAllocSize));
        }

        // Second arena should be free by now
        // So we could allocate arenaSize - firstArenaAllocSize bytes with a buffer of alignment
        // which shouldn't return a nullptr
        void* memory = tArena1.targetArena->malloc(this->_arenaSize - firstTArenaAllocSize - alignment);
        EXPECT_NE(nullptr, memory);
    }
}


/**
 * @brief Verify that @ref TempArena::allocBytes returns a non-nullptr in an arena with free space.
 */
TEST_F(TempArenaTests, Malloc_ReturnsNonNullValue)
{
    auto tArena1      = pgn::TempArena(this->_arena);
    const auto memory = tArena1.malloc(512);

    EXPECT_NE(nullptr, memory);
}


TEST_F(TempArenaTests, Calloc_ReturnsNonNullValue)
{
    const auto tArena1 = pgn::TempArena(this->_arena);
    const auto memory  = tArena1.calloc(1, 512);

    EXPECT_NE(nullptr, memory);
}



/**
 * @brief Verify that @ref TempArena::alloc returns a non-nullptr in an arena with free space.
 */
TEST_F(TempArenaTests, Alloc_ReturnsNonNullValue)
{
    auto tArena1      = pgn::TempArena(this->_arena);
    const auto memory = tArena1.alloc<Vec4>(1.0f, 2.0f, 3.0f, 4.0f);

    EXPECT_NE(nullptr, memory);
    EXPECT_EQ(1.0f, memory->x);
    EXPECT_EQ(2.0f, memory->y);
    EXPECT_EQ(3.0f, memory->z);
    EXPECT_EQ(4.0f, memory->w);
}

/**
 * @brief Verify that @ref TempArena::allocV returns a non-empty span in an arena with free space.
 */
TEST_F(TempArenaTests, AllocV_ReturnsNonNullValue)
{
    auto tArena1      = pgn::TempArena(this->_arena);
    const auto memory = tArena1.allocV<Vec4>(10);

    EXPECT_EQ(10, memory.size());
}
