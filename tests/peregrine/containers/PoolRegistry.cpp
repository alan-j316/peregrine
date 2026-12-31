/**
 * @file PoolRegistry.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: October 31, 2026
 *
 * @brief Verifies internal functions of pool registry.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include "Utils.h"

#include <cstddef>
#include <gtest/gtest.h>
#include <peregrine/containers/Containers.h>

namespace
{
    /// @brief Test fixture for @ref pgn::PoolRegistry.
    class PoolRegistryTests: public testing::Test
    {
    public:
        using T                               = Vec4;
        static constexpr size_t ELEMENT_COUNT = 1024;
        pgn::PoolRegistry<Vec4, ELEMENT_COUNT> vecPool{};
    };


    /// +---------------------------------------------------------------------------------------+
    /// |                                 STATIC TESTS                                          |
    /// +---------------------------------------------------------------------------------------+
    namespace static_tests
    {
        constexpr size_t V4_SIZE     = sizeof(Vec4);
        constexpr size_t BITSET_SIZE = sizeof(pgn::RegistryBitset);

        using namespace pgn;
        /// @test Verify that the pool registry only occupies the expected size.
        /// @note The test verifies that the internal data structure doesn't scale linearly with number of objects.
        // Zero sized arrays are not allowed so we have to have at least a 1 sized array, that combined
        // with the alignment of Vec4 will result in (24 bytes rounded to the next 16 byte boundary)
        static_assert(sizeof(PoolRegistry<Vec4, 0>) == 32);
        // NOTE: Since the Vec4 has an alignment of 16 bytes the registry will occupy 16 bytes even
        //       the real byte size is 24 (16 for Vec4 + 8 for Bitset)
        static_assert(sizeof(PoolRegistry<Vec4, 1>) == 32);
        static_assert(sizeof(PoolRegistry<Vec4, 3>) == 64);
        static_assert(sizeof(PoolRegistry<Vec4, 63>) == 63 * V4_SIZE + 16);
        static_assert(sizeof(PoolRegistry<Vec4, 64>) == 64 * V4_SIZE + 16);
        static_assert(sizeof(PoolRegistry<Vec4, 65>) == 65 * V4_SIZE + 16);
        static_assert(sizeof(PoolRegistry<Vec4, 1023>) == 1023 * V4_SIZE + 16 * sizeof(BITSET_SIZE));
        static_assert(sizeof(PoolRegistry<Vec4, 1024>) == 1024 * V4_SIZE + 16 * sizeof(BITSET_SIZE));
        // The increase in bitfields is due to the alignment and not the space actually occupied by the Bitset.
        static_assert(sizeof(PoolRegistry<Vec4, 1025>) == 1025 * V4_SIZE + 18 * sizeof(BITSET_SIZE));
    } // namespace static_tests

} // namespace



/// +---------------------------------------------------------------------------------------+
/// |                           CREATE TESTS                                                |
/// +---------------------------------------------------------------------------------------+

TEST_F(PoolRegistryTests, Create_GetsAValidObjectTillFullBlockIsExhausted)
{
    for (size_t i = 0; i < ELEMENT_COUNT; ++i)
    {
        T* allocation = vecPool.create(1.0f, 2.0f, 3.0f, 4.0f);
        EXPECT_NE(nullptr, allocation);
    }
}


TEST_F(PoolRegistryTests, Create_InstantiatesObjectWithParameters)
{
    const T* vec = vecPool.create(1, 2, 3, 4);
    EXPECT_FLOAT_EQ(1.0f, vec->x);
    EXPECT_FLOAT_EQ(2.0f, vec->y);
    EXPECT_FLOAT_EQ(3.0f, vec->z);
    EXPECT_FLOAT_EQ(4.0f, vec->w);
}



/// +---------------------------------------------------------------------------------------+
/// |                           FREE TESTS                                                  |
/// +---------------------------------------------------------------------------------------+

TEST_F(PoolRegistryTests, Free_FreesTheObject)
{
    const T* pVec = vecPool.create(1, 2, 3, 4);
    // To check if item is freed we can use size
    // and in case of single allocation check if its free
    vecPool.free(pVec);

    EXPECT_EQ(0, vecPool.size());
    EXPECT_TRUE(vecPool.empty());
}


TEST_F(PoolRegistryTests, Free_CanFreeMultipleObjects)
{
    // Fill the pool
    std::array<T*, ELEMENT_COUNT> pObjects{};
    for (auto& pObject : pObjects)
    {
        pObject = vecPool.create(1.0f, 2.0f, 3.0f, 4.0f);
    }

    // Free all the objects
    for (const auto& pObj : pObjects)
    {
        vecPool.free(pObj);
    }

    // Assert pool is empty
    EXPECT_EQ(0, vecPool.size());
    EXPECT_TRUE(vecPool.empty());
}


TEST_F(PoolRegistryTests, Free_StaggeredFree_FreesMultipleObjects)
{
    // Fill the pool
    std::array<T*, ELEMENT_COUNT> pObjects{};
    for (auto& object : pObjects)
    {
        object = vecPool.create(1.0f, 2.0f, 3.0f, 4.0f);
    }

    // Free all the objects
    size_t numFreed = 0;
    for (size_t i = 0; i < ELEMENT_COUNT; i += 2)
    {
        vecPool.free(pObjects[i]);
        ++numFreed;
    }

    // Assert number of used objects/slots is total capacity - free count
    EXPECT_EQ(ELEMENT_COUNT - numFreed, vecPool.size());
}


// Non Powers of 2 takes a separate path as power of 2 divides can be converted to shifts.
TEST_F(PoolRegistryTests, Free_CanFreeInstancesWithNonPowerOf2Sizes)
{
    // TEST SETUP
    struct Vec3
    { float x, y, z; };
    constexpr auto eleCount = 512;


    pgn::PoolRegistry<Vec3, eleCount> vec3Pool;
    // Fill the pool
    std::array<Vec3*, eleCount> objects{};
    for (auto& object : objects)
    {
        object = vec3Pool.create(1.0f, 2.0f, 3.0f);
    }

    // Free all the objects
    for (const auto& obj : objects)
    {
        vec3Pool.free(obj);
    }

    // Assert pool is empty
    EXPECT_EQ(0, vec3Pool.size());
    EXPECT_TRUE(vec3Pool.empty());
}


TEST_F(PoolRegistryTests, CreateCanCreateObjectsAfterFreed)
{
    // Create 5 objects
    const auto* pObj1                  = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj2 = vecPool.create(1, 2, 3, 4);
    const auto* pObj3                  = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj4 = vecPool.create(1, 2, 3, 4);
    const auto* pObj5                  = vecPool.create(1, 2, 3, 4);

    // Free 3 objects
    vecPool.free(pObj1);
    vecPool.free(pObj3);
    vecPool.free(pObj5);

    // Try to allocate count - 2 elements
    for (size_t i = 0; i < ELEMENT_COUNT - 2; ++i)
    {
        T* allocation = vecPool.create(1.0f, 2.0f, 3.0f, 4.0f);
        EXPECT_NE(nullptr, allocation);
    }
}



/// +---------------------------------------------------------------------------------------+
/// |                           EMPTY TESTS                                                 |
/// +---------------------------------------------------------------------------------------+

TEST_F(PoolRegistryTests, Empty_ReturnsTrueForPoolWithoutAllocations) { ASSERT_TRUE(this->vecPool.empty()); }


TEST_F(PoolRegistryTests, Empty_ReturnsFalseAfterAllocation)
{
    [[maybe_unused]] const T* vec = vecPool.create(1, 2, 3, 4);
    EXPECT_FALSE(vecPool.empty());
}



/// +---------------------------------------------------------------------------------------+
/// |                            FULL TESTS                                                 |
/// +---------------------------------------------------------------------------------------+

TEST_F(PoolRegistryTests, Full_ReturnsFalseForPoolWithoutAllocations) { ASSERT_FALSE(this->vecPool.full()); }


TEST_F(PoolRegistryTests, Full_ReturnsFalseAfterSingleAllocation)
{
    [[maybe_unused]] const T* vec = vecPool.create(1, 2, 3, 4);
    EXPECT_FALSE(vecPool.full());
}


TEST_F(PoolRegistryTests, Full_ReturnsTrueAfterReachingMaxAllocations)
{
    for (size_t i = 0; i < ELEMENT_COUNT; ++i)
    {
        static_cast<void>(vecPool.create(1.0f, 2.0f, 3.0f, 4.0f));
    }
    EXPECT_TRUE(vecPool.full());
}


/// +---------------------------------------------------------------------------------------+
/// |                           RESET TESTS                                                 |
/// +---------------------------------------------------------------------------------------+

TEST_F(PoolRegistryTests, Reset_ResetsThePool)
{
    // We can that reset is working by making a few allocations and then calling reset
    // and validating if full is false and empty is true.
    for (size_t i = 0; i < ELEMENT_COUNT; ++i)
    {
        static_cast<void>(vecPool.create(1.0f, 2.0f, 3.0f, 4.0f));
    }

    // Reset the registry
    vecPool.reset();

    EXPECT_FALSE(vecPool.full());
    EXPECT_TRUE(vecPool.empty());
}



/// +---------------------------------------------------------------------------------------+
/// |                           CAPACITY & SIZE TESTS                                       |
/// +---------------------------------------------------------------------------------------+

TEST_F(PoolRegistryTests, Capacity_ReturnsTheTotalCapacity) { EXPECT_EQ(ELEMENT_COUNT, vecPool.capacity()); }


TEST_F(PoolRegistryTests, Size_ReturnsZeroInitially) { EXPECT_EQ(0, vecPool.size()); }


TEST_F(PoolRegistryTests, Size_ReturnsOneAfterSingleAllocation)
{
    static_cast<void>(vecPool.create(1.0f, 2.0f, 3.0f, 4.0f));
    EXPECT_EQ(1, vecPool.size());
}


TEST_F(PoolRegistryTests, Size_ReturnsValidCountAfterMultipleAllocations)
{
    for (size_t i = 0; i < ELEMENT_COUNT; ++i)
    {
        static_cast<void>(vecPool.create(1.0f, 2.0f, 3.0f, 4.0f));
    }

    EXPECT_EQ(ELEMENT_COUNT, vecPool.size());
}


TEST_F(PoolRegistryTests, Size_ReturnsCountAfterSingleFree)
{
    // Create 5 objects
    const auto* pObj1                  = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj2 = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj3 = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj4 = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj5 = vecPool.create(1, 2, 3, 4);

    // Free 1
    vecPool.free(pObj1);

    // Size must return 4
    EXPECT_EQ(4, vecPool.size());
}



TEST_F(PoolRegistryTests, Size_ReturnsCountAfterManyFrees)
{
    // Create 5 objects
    const auto* pObj1                  = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj2 = vecPool.create(1, 2, 3, 4);
    const auto* pObj3                  = vecPool.create(1, 2, 3, 4);
    [[maybe_unused]] const auto* pObj4 = vecPool.create(1, 2, 3, 4);
    const auto* pObj5                  = vecPool.create(1, 2, 3, 4);

    // Free 3 objects
    vecPool.free(pObj1);
    vecPool.free(pObj3);
    vecPool.free(pObj5);

    // Size must return 2
    EXPECT_EQ(2, vecPool.size());
}
