/**
 * @file ExternallyManagedTLSFTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: September 08, 2026
 *
 * @brief Verify externally memory managed tlsf allocation, free, and helper function logic.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "TLSFTestSetup.h"

#include <array>
#include <gtest/gtest.h>
#include <peregrine/allocators/TLSF.h>
#include <peregrine/utils/Constants.h>
#include <utility>




namespace
{
    /**************************************
     *            TEST SETUP              *
     **************************************/
    using namespace pmm::constants;

    struct TLSFMappingInsertParams
    {
        size_t allocationSize, flIndex, slIndex;

        friend std::ostream& operator<<(std::ostream& os, const TLSFMappingInsertParams& params)
        {
            os << std::format("Size: {}, Expected FL: {}, Expected SL: {}", params.allocationSize, params.flIndex,
                              params.slIndex);
            return os;
        }
    };


    /// @brief Test fixture for TLSF mapping insert function.
    class ExternallyManagedTLSF_MappingInsertTests: public testing::TestWithParam<TLSFMappingInsertParams>
    {};

    INSTANTIATE_TEST_SUITE_P(
        TLSF_InternalMappingTests, ExternallyManagedTLSF_MappingInsertTests,
        ::testing::Values(TLSFMappingInsertParams{ .allocationSize = 64, .flIndex = 0, .slIndex = 0 },
                          TLSFMappingInsertParams{ .allocationSize = 65, .flIndex = 0, .slIndex = 1 },
                          TLSFMappingInsertParams{ .allocationSize = 66, .flIndex = 0, .slIndex = 2 },
                          TLSFMappingInsertParams{ .allocationSize = 127, .flIndex = 0, .slIndex = 63 },
                          TLSFMappingInsertParams{ .allocationSize = 128, .flIndex = 1, .slIndex = 0 },
                          TLSFMappingInsertParams{ .allocationSize = 256, .flIndex = 2, .slIndex = 0 },
                          TLSFMappingInsertParams{ .allocationSize = 512, .flIndex = 3, .slIndex = 0 },
                          TLSFMappingInsertParams{ .allocationSize = 1024, .flIndex = 4, .slIndex = 0 },
                          TLSFMappingInsertParams{ .allocationSize = 513, .flIndex = 3, .slIndex = 0 },
                          TLSFMappingInsertParams{ .allocationSize = 520, .flIndex = 3, .slIndex = 1 },
                          TLSFMappingInsertParams{ .allocationSize = 1000, .flIndex = 3, .slIndex = 61 },
                          TLSFMappingInsertParams{ .allocationSize = 1_MB, .flIndex = 14, .slIndex = 0 },
                          TLSFMappingInsertParams{ .allocationSize = 1_MB + 16_KB, .flIndex = 14, .slIndex = 1 },
                          TLSFMappingInsertParams{ .allocationSize = 1_GB, .flIndex = 24, .slIndex = 0 }));


    /// @brief Test fixture for TLSF mapping search function.
    class ExternallyManagedTLSF_MappingSearchTests: public testing::TestWithParam<TLSFMappingInsertParams>
    {};

    INSTANTIATE_TEST_SUITE_P(TLSF_InternalMappingTests, ExternallyManagedTLSF_MappingSearchTests,
                             ::testing::Values(
                                 // Minimum value index (our LSB is considered to be 64 or 2^6)
                                 // 0000 0001 -> <FL=0, SL=0>
                                 TLSFMappingInsertParams{ .allocationSize = 64, .flIndex = 0, .slIndex = 0 },
                                 // Values that are clamped to the minimum allocation size of 64 bytes(2^6)
                                 // 0000 0100 -> <FL=2, SL=0>
                                 TLSFMappingInsertParams{ .allocationSize = 256, .flIndex = 2, .slIndex = 0 },
                                 // 0000 0101 -> <FL=2, SL=1>
                                 TLSFMappingInsertParams{ .allocationSize = 257, .flIndex = 2, .slIndex = 1 },
                                 // 0000 0111 Rounded to next block(0000 1000)-> <FL=3, SL=0>
                                 TLSFMappingInsertParams{ .allocationSize = 511, .flIndex = 3, .slIndex = 0 },
                                 TLSFMappingInsertParams{ .allocationSize = 66, .flIndex = 0, .slIndex = 2 },
                                 // FL-4, SL-61 as the buckets are 61 [1000, 1008), 62 [1008, 1016), 63 [1016, 1024)
                                 TLSFMappingInsertParams{ .allocationSize = 1000, .flIndex = 3, .slIndex = 61 },
                                 TLSFMappingInsertParams{ .allocationSize = 1018, .flIndex = 4, .slIndex = 0 },
                                 TLSFMappingInsertParams{ .allocationSize = 1024, .flIndex = 4, .slIndex = 0 },
                                 TLSFMappingInsertParams{ .allocationSize = 1025, .flIndex = 4, .slIndex = 1 },
                                 TLSFMappingInsertParams{ .allocationSize = 1_MB, .flIndex = 14, .slIndex = 0 },
                                 // 1 MB nicely packs into the 14nth fl index
                                 // And our sl index range at than size is 2^20(1MB) / 64(buckets) = 16KB(2^14)
                                 // so it will fall into the [1MB_16KB, 1MB_32KB) bucket at index 1, due to rounding.
                                 TLSFMappingInsertParams{ .allocationSize = 1_MB + 15_KB, .flIndex = 14, .slIndex = 1 },
                                 TLSFMappingInsertParams{ .allocationSize = 1_MB + 16_KB, .flIndex = 14, .slIndex = 1 },
                                 TLSFMappingInsertParams{ .allocationSize = 1_MB + 17_KB, .flIndex = 14, .slIndex = 2 },
                                 TLSFMappingInsertParams{ .allocationSize = 1_GB, .flIndex = 24, .slIndex = 0 }));

    /**************************************
     *           STATIC TESTS             *
     **************************************/

    namespace static_tests
    {
        /** @test Verify that externally memory manged tlsf doesn't have a non-trivial destructor.
         *  @note Since we cant really confirm if a buffer is freed and we only delete[] buffer in the dtor of
         *        TLSF. So, we can check if it is trivially destructible to ensure memory is freed in the tlsf in
         *        externally memory managed mode.
         */
        static_assert(std::is_trivially_destructible_v<pmm::TLSF<pmm::MemPolicy::External>> == true);
    } // namespace static_tests

} // namespace



/**************************************
 *                                    *
 *           RUNTIME TESTS            *
 *                                    *
 **************************************/

/**************************************
 *           INITIALIZATIONS          *
 **************************************/

TEST_F(ExternallyManagedTLSFTests, Ctor_InitializesTLSFWithTheGivenBytes) { EXPECT_EQ(tlsfSize, tlsf.size()); }


TEST_F(ExternallyManagedTLSFTests, TLSFHasZeroUsedSizeInitially) { EXPECT_EQ(0, tlsf.usedSize()); }


TEST_F(ExternallyManagedTLSFTests, TLSFHasFreeSpaceEqualToSizeInitially) { EXPECT_EQ(tlsfSize, tlsf.freeSize()); }


TEST_F(ExternallyManagedTLSFTests, MoveCtor_CopiesAttributesToNewObject)
{
    const pmm::TLSF<pmm::MemPolicy::External> tlsf2 = std::move(tlsf);
    EXPECT_EQ(tlsfSize, tlsf2.freeSize());
    EXPECT_EQ(tlsfSize, tlsf2.size());
    EXPECT_EQ(0, tlsf2.usedSize());
}


/// @test Verify that the move constructor moves all the internal allocator state, enabling allocations
///       with the new instance.
TEST_F(ExternallyManagedTLSFTests, MoveCtor_MovesAllocatorEnablingAllocationsWithNewAllocator)
{
    pmm::TLSF<pmm::MemPolicy::External> tlsf2 = std::move(tlsf);
    const auto mem                            = tlsf2.malloc(512);
    EXPECT_NE(nullptr, mem);
}


/// @test Verify that the move assign operator moves all the internal allocator state, enabling allocations
///       with the new instance.
TEST_F(ExternallyManagedTLSFTests, MoveAssignOperator_MovesAllocatorEnablingAllocationsWithNewAllocator)
{
    const auto internalBuffer = new uint8_t[512];
    pmm::TLSF<pmm::MemPolicy::External> tlsf2(internalBuffer, 512);
    tlsf2 = std::move(tlsf);
    delete[] internalBuffer;

    const auto mem = tlsf2.malloc(512);
    EXPECT_NE(nullptr, mem);
}

/**************************************
 *            ALLOC BYTES             *
 **************************************/

/**
 * @test Verify that malloc returns an address aligned to sizeof(void*) bytes
 *       given no alignment was passed-in.
 */
TEST_F(ExternallyManagedTLSFTests, Malloc_Returns8ByteAlignedAddressByDefault)
{
    // Misalign bytes to 2
    [[maybe_unused]] void* misalignedBytes = tlsf.malloc(2, 2);

    void* bytes = tlsf.malloc(8);

    const auto address = reinterpret_cast<uintptr_t>(bytes);
    EXPECT_EQ(0, address % sizeof(void*));
}


TEST_F(ExternallyManagedTLSFTests, Malloc_ReturnsProvidedByteAlignedAddress)
{
    constexpr auto byteAlignment = 32;
    void* bytes                  = tlsf.malloc(128, byteAlignment);

    const auto address = reinterpret_cast<uintptr_t>(bytes);
    EXPECT_EQ(0, address % byteAlignment);
}


TEST_F(ExternallyManagedTLSFTests, Malloc_ReturnsNonNullPtrWhenAllocatingMemoryLessThanTLSFSize)
{
    void* bytes = tlsf.malloc(256);

    EXPECT_NE(nullptr, bytes);
}


TEST_F(ExternallyManagedTLSFTests, Malloc_ReturnsNonNullPtrWhenAllocatingMemoryEqualTLSFSize)
{

    // 15 bytes used for worst case alignment, 16-bytes for header, and 4 bytes for offset.
    void* bytes = tlsf.malloc(tlsfSize - 64);

    EXPECT_NE(nullptr, bytes);
}


TEST_F(ExternallyManagedTLSFTests, Malloc_SubsequentAllocationDoNotCorruptMemory)
{
    constexpr auto bufferLength = 8;
    // Given two contiguous block of memory allocated back to back
    const auto firstAlloc = static_cast<int*>(tlsf.malloc(bufferLength * sizeof(int)));
    for (size_t i = 0; i < bufferLength; ++i)
    {
        firstAlloc[i] = static_cast<int>(i + 5);
    }

    const auto secondAlloc = static_cast<int*>(tlsf.malloc(bufferLength * sizeof(int)));
    for (size_t i = 0; i < bufferLength; ++i)
    {
        secondAlloc[i] = static_cast<int>(i + 7);
    }

    // When read back there is no corruption
    for (size_t i = 0; i < bufferLength; ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 5), firstAlloc[i]);
        EXPECT_EQ(static_cast<int>(i + 7), secondAlloc[i]);
    }
}


TEST_F(ExternallyManagedTLSFTests, Malloc_HeaderIsPreservedInAddressBeforeGivenAddress)
{
    // NOTE: This tests works on the premise that the allocated memory follows a
    // [Header][Padding][OffsetToHeader][Ptr given to user] pattern
    // and the OffsetToHeader is not itself corrupted.
    constexpr auto allocSize = 64;
    auto bytes               = static_cast<uint8_t*>(tlsf.malloc(allocSize));
    using Offset_t           = pmm::TLSF<pmm::MemPolicy::External>::HeaderOffsetType;
    using Header_t           = pmm::TLSF<pmm::MemPolicy::External>::Header;

    const auto offset = reinterpret_cast<Offset_t*>(bytes - sizeof(Offset_t));
    const auto header = reinterpret_cast<Header_t*>(bytes - *offset);

    const auto expectedSize = *offset + allocSize;
    // Padding equals the size left in the in offset after subtracting size of Header and HeaderOffset
    const auto expectedPadding = *offset - (sizeof(Offset_t) + sizeof(Header_t));
    EXPECT_EQ(expectedSize, header->getSize());
    EXPECT_EQ(expectedPadding, header->padding);
}


TEST_F(ExternallyManagedTLSFTests, Calloc_ReturnsValidMemoryAddress)
{
    static constexpr auto numAllocations = 10;
    const auto allocation                = tlsf.calloc(numAllocations, sizeof(int));
    EXPECT_NE(nullptr, allocation);
}


TEST_F(ExternallyManagedTLSFTests, Calloc_ReturnsWriteableMemory)
{
    static constexpr auto numAllocations = 10;
    auto arr                             = static_cast<int*>(tlsf.calloc(numAllocations, sizeof(int)));
    for (int i = 0; i < numAllocations; ++i)
    {
        arr[i] = i + 316;
    }
    static_cast<void>(tlsf.malloc(40));

    for (int i = 0; i < numAllocations; ++i)
    {
        EXPECT_EQ(i + 316, arr[i]);
    }
}


TEST_F(ExternallyManagedTLSFTests, Calloc_ReturnsZeroedOutMemory)
{
    static constexpr auto numAllocations = 10;
    auto arr                             = static_cast<int*>(tlsf.calloc(numAllocations, sizeof(int)));
    for (int i = 0; i < numAllocations; ++i)
    {
        EXPECT_EQ(0, arr[i]);
    }
}


/// @test Verify that free marks the internal buffer as free.
/// @note While we can't directly test this, we can allocate a near full size
///       allocation and requesting a larger allocation after free shouldn't trigger
///       an out-of-memory exception.
TEST_F(ExternallyManagedTLSFTests, MFree_FreeTheBuffer)
{
    // Leeway to ensure the allocation passes.
    constexpr auto leeway = 32;
    const auto firstMem   = tlsf.malloc(tlsfSize - leeway);
    tlsf.mfree(firstMem);
    // If the allocation fails this will trigger an exception in DEBUG
    // and its UB in Release Mode(without SafeMode)
    const auto secondMem = tlsf.malloc(tlsfSize - leeway);
    EXPECT_NE(nullptr, secondMem);
}

/// @test Verify that free perform right only coalesce (latest allocations are freed in order).
///       AllocA, AllocB, AllocC, FreeB, FreeA
TEST_F(ExternallyManagedTLSFTests, MFree_PerformsRightOnlyCoalesce)
{
    // Total Memory size is 2KB so this would around half the memory or more.
    constexpr size_t firstAllocSize{ 128_KB }, secondAllocSize{ 64_KB }, thirdAllocSize{ 255 };
    const auto firstAlloc                  = tlsf.malloc(firstAllocSize);
    const auto secondAlloc                 = tlsf.malloc(secondAllocSize);
    [[maybe_unused]] const auto thirdAlloc = tlsf.malloc(thirdAllocSize);

    tlsf.mfree(secondAlloc);
    tlsf.mfree(firstAlloc);

    // There should be two free blocks since we didn't free the middle block
    // so, we can allocate a buffer of size firstSize + secondSize and another that has the remainingSize
    // with leeway.
    // We need a larger leeway here to account for the fact that tlsf rounds up the size requirement to the next nearest
    // SL boundary and at nearly 2MB, it will be 16_KB((2MB - 1MB) / (2^6)) where 6 is the L value; 16_KB.
    const auto fourthAlloc = tlsf.malloc(tlsfSize - (firstAllocSize + secondAllocSize + thirdAllocSize + 16_KB));
    const auto fifthAlloc  = tlsf.malloc(firstAllocSize + secondAllocSize - 32);
    EXPECT_NE(nullptr, fourthAlloc);
    EXPECT_NE(nullptr, fifthAlloc);
}


/// @test Verify that free perform left-only coalesce (first allocations are freed in order).
///       AllocA, AllocB, AllocC, FreeA, FreeB.
TEST_F(ExternallyManagedTLSFTests, MFree_PerformsLeftOnlyCoalesce)
{
    // Total Memory size is 2KB so this would around half the memory or more.
    constexpr size_t firstAllocSize{ 128_KB }, secondAllocSize{ 64_KB }, thirdAllocSize{ 255 };
    const auto firstAlloc                  = tlsf.malloc(firstAllocSize);
    const auto secondAlloc                 = tlsf.malloc(secondAllocSize);
    [[maybe_unused]] const auto thirdAlloc = tlsf.malloc(thirdAllocSize);

    tlsf.mfree(firstAlloc);
    tlsf.mfree(secondAlloc);

    // There should be two free blocks since we didn't free the middle block
    // so, we can allocate a buffer of size firstSize + secondSize and another that has the remainingSize
    // with leeway.
    // We need a larger leeway here to account for the fact that tlsf rounds up the size requirement to the next nearest
    // SL boundary and at nearly 2MB, it will be 16_KB((2MB - 1MB) / (2^6)) where 6 is the L value; 16_KB.
    const auto fourthAlloc = tlsf.malloc(tlsfSize - (firstAllocSize + secondAllocSize + thirdAllocSize + 16_KB));
    const auto fifthAlloc  = tlsf.malloc(firstAllocSize + secondAllocSize - 32);
    EXPECT_NE(nullptr, fourthAlloc);
    EXPECT_NE(nullptr, fifthAlloc);
}


/// @test Verify that free perform right only coalesce (allocations freed in a mixed order).
///       AllocA, AllocB, AllocC, FreeC, FreeA, FreeB.
TEST_F(ExternallyManagedTLSFTests, MFree_PerformsMixedCoalesce)
{
    // Total Memory size is 2KB so this would around half the memory or more.
    constexpr auto firstAllocSize{ 512 }, secondAllocSize{ 128 }, thirdAllocSize{ 255 };
    const auto firstAlloc  = tlsf.malloc(firstAllocSize);
    const auto secondAlloc = tlsf.malloc(secondAllocSize);
    const auto thirdAlloc  = tlsf.malloc(thirdAllocSize);

    tlsf.mfree(thirdAlloc);
    tlsf.mfree(firstAlloc);
    tlsf.mfree(secondAlloc);

    // Here 128 is leeway
    const auto fourthAlloc = tlsf.malloc(tlsfSize - 64);
    EXPECT_NE(nullptr, fourthAlloc);
}


TEST_F(ExternallyManagedTLSFTests, MFree_PerformRightCoalesceWithMultipleAllocations)
{
    std::vector<void*> allocations;
    constexpr auto leeway            = 32;
    constexpr auto perAllocationSize = 2_KB;
    const auto numAllocations        = tlsfSize / (perAllocationSize + leeway);
    // Allocate memory
    for (size_t i = 0; i < numAllocations; ++i)
    {
        allocations.push_back(tlsf.malloc(perAllocationSize));
    }

    // Free memory
    // Note size_t can wrap around when hitting --1, so we can internally use zero index.
    for (size_t i = numAllocations; i > 0; --i)
    {
        tlsf.mfree(allocations[i - 1]);
    }

    // Try allocating a new full size allocation
    const auto finalAllocation = tlsf.malloc(tlsfSize - leeway);
    EXPECT_NE(nullptr, finalAllocation);
}


TEST_F(ExternallyManagedTLSFTests, MFree_PerformLeftCoalesceWithMultipleAllocations)
{
    std::vector<void*> allocations;
    constexpr auto leeway            = 32;
    constexpr auto perAllocationSize = 2_KB;
    const auto numAllocations        = tlsfSize / (perAllocationSize + leeway);
    // Allocate memory
    for (size_t i = 0; i < numAllocations; ++i)
    {
        allocations.push_back(tlsf.malloc(perAllocationSize));
    }

    // Free memory
    // Note size_t can wrap around when hitting --1, so we can internally use zero index.
    for (size_t i = numAllocations; i > 0; --i)
    {
        tlsf.mfree(allocations[i - 1]);
    }

    // Try allocating a new full size allocation
    const auto finalAllocation = tlsf.malloc(tlsfSize - leeway);
    EXPECT_NE(nullptr, finalAllocation);
}


TEST_F(ExternallyManagedTLSFTests, MFree_PerformCoalesceWithMixedIntermittentFrees)
{
    std::vector<void*> allocations;
    constexpr auto leeway            = 32;
    constexpr auto perAllocationSize = 2_KB;
    const auto numAllocations        = tlsfSize / (perAllocationSize + leeway);
    // Allocate memory
    for (size_t i = 0; i < numAllocations; ++i)
    {
        allocations.push_back(tlsf.malloc(perAllocationSize));
    }

    // Free memory
    // Note size_t can wrap around when hitting --1, so we can internally use zero index.
    for (size_t i = 0; i < numAllocations; i += 2) // Free even indexed allocations
    {
        tlsf.mfree(allocations[i]);
    }
    for (size_t i = 1; i < numAllocations; i += 2) // Free odd indexed allocations
    {
        tlsf.mfree(allocations[i]);
    }

    // Try allocating a new full size allocation
    const auto finalAllocation = tlsf.malloc(tlsfSize - leeway);
    EXPECT_NE(nullptr, finalAllocation);
}


TEST_F(ExternallyManagedTLSFTests, Free_CallsClassDestructorForNonTrivialTypes)
{
    int numDestructorCalls = 0;
    const auto nonTrivial  = tlsf.alloc<DestructionTracker>(&numDestructorCalls);

    tlsf.free(nonTrivial);
    EXPECT_EQ(1, numDestructorCalls);
}


TEST_F(ExternallyManagedTLSFTests, Free_FreesMemoryForNewAllocations)
{
    const auto firstAlloc = tlsf.alloc<LargeData<tlsfSize - 1_KB>>();
    tlsf.free(firstAlloc);

    // This trigger assertion in debug if the memory is not freed
    const auto newAlloc = tlsf.alloc<LargeData<tlsfSize - 1_KB>>();
    EXPECT_NE(nullptr, newAlloc);
}


TEST_F(ExternallyManagedTLSFTests, FreeV_FreesMemoryForSubsequentAllocations)
{

    // NOTE: 64 bytes is some leeway for buffer header and alignment
    constexpr auto leeway = 64;
    // Should saturate the buffer as 4 * 1200 = 4800, near buffer size of 5_KB
    // Allocate some test data
    const auto listData = tlsf.allocV<int>(1200);
    // Free it
    tlsf.freeV(listData);

    const auto intV = tlsf.allocV<int>(tlsfSize / sizeof(int) - leeway);

    // Allocate Memory
    for (size_t i = 0; i < intV.size(); ++i)
    {
        intV[i] = static_cast<int>(i + 316);
    }

    // Verify the allocation is successful with data writes
    for (size_t i = 0; i < intV.size(); ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 316), intV[i]);
    }
}


TEST_F(ExternallyManagedTLSFTests, FreeV_CallsClassDestructorForNonTrivialTypes)
{
    // @Warning Not thread safe
    int numDestructorCalls       = 0;
    constexpr auto numAllocation = 500;
    auto nonTrivial              = tlsf.allocV<DestructionTracker>(numAllocation);
    for (auto& item : nonTrivial)
    {
        item.destructorCalledCount = &numDestructorCalls;
    }

    tlsf.freeV(nonTrivial);

    EXPECT_EQ(numAllocation, numDestructorCalls);
}



/**************************************
 *              RESIZE                *
 **************************************/

TEST_F(ExternallyManagedTLSFTests, Resize_SameSizeReturnsSameAddress)
{
    constexpr auto oldSize = 1_KB, newSize = 1_KB;
    // Note: While the test uses two variables for holding old and resized memory address, it is not
    //       recommended for production use since that can lead to dangling pointers and memory corruptions
    //       (if data is written to it).
    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize);

    EXPECT_NE(nullptr, resized);
    EXPECT_EQ(mem, resized);
}


/// @test Verify that when resizing to a larger size and the buffer having enough headroom for expansion
///       the returned address is the same.
TEST_F(ExternallyManagedTLSFTests, Resize_LargerSizeAndBufferHavingEnoughRoomForExpansion_ReturnsSameAddress)
{
    // To test this we need to allocate near the limits of tlsf and ensure no split
    // So we just need to leave enough room for the header expansion, any padding requirements, and
    // the offset.
    constexpr auto headerSize        = sizeof(Header);
    constexpr auto offset            = sizeof(Offset_t);
    constexpr auto worstAlignPadding = 7; // Since the default aligned is 8, but we can provide this value.
    constexpr auto oldSize           = tlsfSize - (headerSize + offset + worstAlignPadding);
    constexpr auto newSize           = oldSize + 5;

    const auto mem     = tlsf.malloc(oldSize, 8);
    const auto resized = tlsf.resize(mem, oldSize, newSize);

    EXPECT_NE(nullptr, resized);
    EXPECT_EQ(mem, resized);
}


/// @test Verify that when resizing a buffer to a smaller size with the size difference
///       smaller than split threshold, returns the same memory address.
TEST_F(ExternallyManagedTLSFTests, Resize_ToSmallerSize_SizeDiffSmallerThanSplitThreshold_ReturnsSameAddress)
{
    constexpr auto oldSize = 1_KB, newSize = 1_KB - (pmm::TLSF<pmm::MemPolicy::External>::SPLIT_SIZE_THRESHOLD - 1);
    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize);

    EXPECT_NE(nullptr, resized);
    EXPECT_EQ(mem, resized);
}


/// @test Verify that when resizing a buffer to a smaller size with the size difference
///       equalling split threshold, returns the same memory address.
TEST_F(ExternallyManagedTLSFTests, Resize_ToSmallerSize_SizeDiffEqualToSplitThreshold_ReturnsSameAddress)
{
    constexpr auto oldSize = 1_KB, newSize = 1_KB - (pmm::TLSF<pmm::MemPolicy::External>::SPLIT_SIZE_THRESHOLD);

    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize);

    EXPECT_NE(nullptr, resized);
    EXPECT_EQ(mem, resized);
}


/// @test Verify that when resizing a buffer to a smaller size with the size difference
///       greater than split threshold, returns the same memory address.
TEST_F(ExternallyManagedTLSFTests, Resize_ToSmallerSize_SizeDiffGreaterThanSplitThreshold_ReturnsSameAddress)
{
    constexpr auto oldSize = 1_KB, newSize = 1_KB - (pmm::TLSF<pmm::MemPolicy::External>::SPLIT_SIZE_THRESHOLD + 1);

    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize);

    EXPECT_NE(nullptr, resized);
    EXPECT_EQ(mem, resized);
}


/// @test Verify that when resizing a buffer that is the latests allocation to a larger size
///       returns same memory address.
TEST_F(ExternallyManagedTLSFTests, Resize_LatestAllocation_LargerSizeReturnsSameAddress)
{
    constexpr auto oldSize = 1_KB, newSize = 5_KB;

    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize);

    EXPECT_NE(nullptr, resized);
    EXPECT_EQ(mem, resized);
}


/// @test Verify that when resizing a buffer that is not the latest allocation to a larger size
///       returns a new memory address.
TEST_F(ExternallyManagedTLSFTests, Resize_NonLatestAllocation_LargerSizeReturnsNewAddress)
{
    constexpr auto oldSize = 1_KB, newSize = 5_KB;

    const auto mem = tlsf.malloc(oldSize);
    static_cast<void>(tlsf.malloc(oldSize)); // Another allocation that makes the resize non-latest
    const auto resized = tlsf.resize(mem, oldSize, newSize);

    EXPECT_NE(nullptr, resized);
    EXPECT_NE(mem, resized);
}


TEST_F(ExternallyManagedTLSFTests, Resize_LatestAllocation_LargerSizeCopiesContentFromOldMemory)
{
    constexpr auto oldSize = 1_KB, newSize = 5_KB;
    constexpr auto elementCount = oldSize / sizeof(int);
    const auto mem              = static_cast<int*>(tlsf.malloc(oldSize));
    for (size_t i = 0; i < elementCount; ++i)
    {
        mem[i] = static_cast<int>(i + 13);
    }

    const auto resized = static_cast<int*>(tlsf.resize(mem, oldSize, newSize));
    for (size_t i = 0; i < elementCount; ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 13), resized[i]);
    }
}


TEST_F(ExternallyManagedTLSFTests, Resize_NonLatestAllocation_LargerSizeCopiesContentFromOldMemory)
{
    constexpr auto oldSize = 1_KB, newSize = 5_KB;
    constexpr auto elementCount = oldSize / sizeof(int);
    const auto mem              = static_cast<int*>(tlsf.malloc(oldSize));
    static_cast<void>(tlsf.malloc(oldSize)); // Another allocation that makes the resize non-latest
    for (size_t i = 0; i < elementCount; ++i)
    {
        mem[i] = static_cast<int>(i + 13);
    }

    const auto resized = static_cast<int*>(tlsf.resize(mem, oldSize, newSize));
    for (size_t i = 0; i < elementCount; ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 13), resized[i]);
    }
}


/// @test Verify that clear clears the TLSF allowing for new allocations.
TEST_F(ExternallyManagedTLSFTests, Clear_ClearsTLSFAllowingForNewAllocations)
{
    // Make some allocations and free
    [[maybe_unused]] const auto mem1 = tlsf.malloc(1_KB);
    [[maybe_unused]] const auto mem2 = tlsf.malloc(11_KB);
    tlsf.mfree(mem1);
    [[maybe_unused]] const auto mem3 = tlsf.malloc(15_KB);
    [[maybe_unused]] const auto mem4 = tlsf.malloc(2_KB);
    [[maybe_unused]] const auto mem5 = tlsf.malloc(2_KB);
    tlsf.mfree(mem4);

    // Clear tlsf
    tlsf.clear();

    // Make an allocation near the buffer size
    const auto newMem = tlsf.malloc(tlsfSize - 32);

    EXPECT_NE(nullptr, newMem);
}


TEST_F(ExternallyManagedTLSFTests, Resize_ToSmallerSize_CreateUsableAdjacentFreeBlock)
{
    constexpr size_t oldSize = 1_KB, newSize = 512;
    const auto mem = static_cast<uint8_t*>(tlsf.malloc(oldSize));
    static_cast<void>(tlsf.resize(mem, oldSize, newSize));

    const auto newMem = static_cast<uint8_t*>(tlsf.malloc(newSize - (sizeof(Header) + sizeof(Offset_t))));

    // The new allocation must be between the old memory boundaries
    EXPECT_GT(newMem, mem);
    EXPECT_LT(newMem, mem + oldSize + 64);
}


/// @test Verify that resizing an element after its neighboring block has been freed
///       expands the current block.
TEST_F(ExternallyManagedTLSFTests, Resize_ToLargerSizeAfterFreeingAdjacent_ReturnsSameAddress)
{
    // Create 3 block A, B, C
    constexpr size_t oldSize = 10_KB, newSize = 15_KB;
    const auto mem1 = static_cast<uint8_t*>(tlsf.malloc(oldSize));
    const auto mem2 = static_cast<uint8_t*>(tlsf.malloc(oldSize));
    static_cast<void>(tlsf.malloc(oldSize));
    // Free B
    tlsf.free(mem2);

    // Extend A
    const auto resizedMem = static_cast<uint8_t*>(tlsf.resize(mem1, oldSize, newSize));

    EXPECT_NE(nullptr, resizedMem);
    EXPECT_EQ(mem1, resizedMem);
}


/// @test Verify that resizing an element after its neighboring block has been freed
///       creates a usable free block.
TEST_F(ExternallyManagedTLSFTests, Resize_ToLargerSizeAfterFreeingAdjacent_CreatesAUsableBlock)
{
    // Create 3 block A, B, C
    constexpr size_t oldSize = 10_KB, newSize = 15_KB;
    const auto mem1 = static_cast<uint8_t*>(tlsf.malloc(oldSize));
    const auto mem2 = static_cast<uint8_t*>(tlsf.malloc(oldSize));
    const auto mem3 = static_cast<uint8_t*>(tlsf.malloc(oldSize));
    // Free B (Middle Block)
    tlsf.free(mem2);

    // Extend A to some value that leaves some free memory
    static_cast<void>(tlsf.resize(mem1, oldSize, newSize));

    const auto newMem = static_cast<uint8_t*>(tlsf.malloc(3_KB));

    // The new allocation must be between the old memory boundaries
    EXPECT_GT(newMem, mem2);
    EXPECT_LT(newMem, mem3);
}


/**************************************
 *    RESIZE WITH NEW ALIGNMENT       *
 **************************************/

TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_SameSizeReturnsAlignedAddress)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 1_KB, newSize = 1_KB;
    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize, alignment);

    EXPECT_NE(nullptr, resized);
    EXPECT_TRUE(reinterpret_cast<uintptr_t>(resized) % alignment == 0);
}


TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_CopiesDataOver)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 1_KB, newSize = 1_KB;
    constexpr auto elementCount = oldSize / sizeof(int);
    const auto mem              = static_cast<int*>(tlsf.malloc(oldSize));
    for (size_t i = 0; i < elementCount; ++i)
    {
        mem[i] = static_cast<int>(i + 13);
    }

    const auto resized = static_cast<int*>(tlsf.resize(mem, oldSize, newSize, alignment));
    for (size_t i = 0; i < elementCount; ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 13), resized[i]);
    }
}


TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_ToSmallerSizeReturnsAlignedAddress)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 2_KB, newSize = 1_KB;
    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize, alignment);

    EXPECT_NE(nullptr, resized);
    EXPECT_TRUE(reinterpret_cast<uintptr_t>(resized) % alignment == 0);
}


TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_ToSmallerSizeCopiesDataUpUntilNewSizeLimit)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 2_KB, newSize = 1_KB;
    constexpr auto elementCount = oldSize / sizeof(int);
    const auto mem              = static_cast<int*>(tlsf.malloc(oldSize));
    for (size_t i = 0; i < elementCount; ++i)
    {
        mem[i] = static_cast<int>(i + 13);
    }

    constexpr auto newElementCount = newSize / sizeof(int);
    const auto resized             = static_cast<int*>(tlsf.resize(mem, oldSize, newSize, alignment));
    for (size_t i = 0; i < newElementCount; ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 13), resized[i]);
    }
}


TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_LatestAllocation_ToLargerSizeReturnsAlignedAddress)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 1_KB, newSize = 2_KB;
    const auto mem     = tlsf.malloc(oldSize);
    const auto resized = tlsf.resize(mem, oldSize, newSize, alignment);

    EXPECT_NE(nullptr, resized);
    EXPECT_TRUE(reinterpret_cast<uintptr_t>(resized) % alignment == 0);
}


TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_LatestAllocation_ToLargerSizeCopiesDataOver)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 1_KB, newSize = 2_KB;
    constexpr auto elementCount = oldSize / sizeof(int);
    const auto mem              = static_cast<int*>(tlsf.malloc(oldSize));
    for (size_t i = 0; i < elementCount; ++i)
    {
        mem[i] = static_cast<int>(i + 13);
    }

    const auto resized = static_cast<int*>(tlsf.resize(mem, oldSize, newSize, alignment));
    for (size_t i = 0; i < elementCount; ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 13), resized[i]);
    }
}


TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_NonLatestAllocation_ToLargerSizeReturnsAlignedAddress)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 1_KB, newSize = 2_KB;
    const auto mem = tlsf.malloc(oldSize);

    static_cast<void>(tlsf.malloc(512));

    const auto resized = tlsf.resize(mem, oldSize, newSize, alignment);

    EXPECT_NE(nullptr, resized);
    EXPECT_TRUE(reinterpret_cast<uintptr_t>(resized) % alignment == 0);
}


TEST_F(ExternallyManagedTLSFTests, Resize_NewAlignment_NonLatestAllocation_ToLargerSizeCopiesDataOver)
{
    constexpr size_t alignment = 128;
    constexpr auto oldSize = 1_KB, newSize = 2_KB;
    constexpr auto elementCount = oldSize / sizeof(int);
    const auto mem              = static_cast<int*>(tlsf.malloc(oldSize));

    static_cast<void>(tlsf.malloc(512));

    for (size_t i = 0; i < elementCount; ++i)
    {
        mem[i] = static_cast<int>(i + 13);
    }

    const auto resized = static_cast<int*>(tlsf.resize(mem, oldSize, newSize, alignment));
    for (size_t i = 0; i < elementCount; ++i)
    {
        EXPECT_EQ(static_cast<int>(i + 13), resized[i]);
    }
}


/**************************************
 *              ALLOC                 *
 **************************************/

TEST_F(ExternallyManagedTLSFTests, Alloc_AllocatesAnObjectInTheTLSF)
{
    const auto vec = tlsf.alloc<Vec4>(1.0f, 2.0f, 3.0f, 4.0f);

    EXPECT_FLOAT_EQ(1.0f, vec->x);
    EXPECT_FLOAT_EQ(2.0f, vec->y);
    EXPECT_FLOAT_EQ(3.0f, vec->z);
    EXPECT_FLOAT_EQ(4.0f, vec->w);
}


TEST_F(ExternallyManagedTLSFTests, Alloc_AlignsToTargetAlignment)
{
    // Allocate a 2 byte alignment forcing a misalignment to 2 bytes
    static_cast<void>(tlsf.malloc(2, 2));

    constexpr auto expectedAlignment = alignof(Vec4);
    [[maybe_unused]] const auto vec  = tlsf.alloc<Vec4>(1.0f, 2.0f, 3.0f, 4.0f);

    EXPECT_EQ(0, reinterpret_cast<uintptr_t>(vec) % expectedAlignment);
}


/**************************************
 *            ALLOC V(ector)           *
 **************************************/

TEST_F(ExternallyManagedTLSFTests, AllocV_ReturnsAContinguousBlockOfMemory)
{
    constexpr auto blockCount = 10;
    const auto vertices       = tlsf.allocV<Vec4>(blockCount);

    EXPECT_EQ(blockCount, vertices.size());
    EXPECT_EQ(blockCount * sizeof(Vec4), vertices.size_bytes());
}


TEST_F(ExternallyManagedTLSFTests, AllocV_SubsequentAllocationDoNotCorruptMemory)
{
    constexpr auto blockCount       = 5;
    constexpr std::array vertexData = {
        1.0f,  2.0f,  3.0f,  4.0f,  5.0f,  6.0f,  7.0f,  8.0f,  9.0f,  10.0f,
        11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f, 17.0f, 18.0f, 19.0f, 20.0f,
    };
    constexpr std::array edgeData = {
        101.0f, 102.0f, 103.0f,  104.0f, 105.0f, 106.0f, 107.0f,  108.0f, 109.0f, 110.0f,
        111.0f, 112.0f, 1013.0f, 114.0f, 115.0f, 116.0f, 1017.0f, 118.0f, 119.0f, 120.0f,
    };

    auto vertices = tlsf.allocV<Vec4>(blockCount);
    auto edges    = tlsf.allocV<Vec4>(blockCount);

    // Write into the first allocated span
    for (size_t i = 0; i < blockCount; ++i)
    {
        vertices[i] = Vec4{ vertexData[i * 4], vertexData[i * 4 + 1], vertexData[i * 4 + 2], vertexData[i * 4 + 3] };
    }

    // Write into the second allocated span
    for (size_t i = 0; i < blockCount; ++i)
    {
        edges[i] = Vec4{ edgeData[i * 4], edgeData[i * 4 + 1], edgeData[i * 4 + 2], edgeData[i * 4 + 3] };
    }


    // Verify data integrity is maintained for both
    for (size_t i = 0; i < blockCount; ++i)
    {
        constexpr auto epsilon = 1e-5;
        const auto vert        = vertices[i];
        EXPECT_NEAR(vertexData[i * 4], vert.x, epsilon);
        EXPECT_NEAR(vertexData[i * 4 + 1], vert.y, epsilon);
        EXPECT_NEAR(vertexData[i * 4 + 2], vert.z, epsilon);
        EXPECT_NEAR(vertexData[i * 4 + 3], vert.w, epsilon);

        const auto edge = edges[i];
        EXPECT_NEAR(edgeData[i * 4], edge.x, epsilon);
        EXPECT_NEAR(edgeData[i * 4 + 1], edge.y, epsilon);
        EXPECT_NEAR(edgeData[i * 4 + 2], edge.z, epsilon);
        EXPECT_NEAR(edgeData[i * 4 + 3], edge.w, epsilon);
    }
}


/**************************************
 *                                    *
 *           INTERNAL TESTS           *
 *                                    *
 **************************************/

// Namespacing is required for testing internal state
namespace pmm
{

    // NOTE: For CTOR tests we are using the fixture allocated tlsf.
    TEST_F(ExternallyManagedTLSFTests, Ctor_CreatesValidFLAndSLBitmaps)
    {
        // Get the FL and SL bitmaps corresponding to our size.
        const auto [flIndex, slIndex] = tlsf._mappingInsert(tlsfSize);
        const auto expectedFLBitmap   = 1ULL << flIndex;
        const auto expectedSLBitmap   = 1ULL << slIndex;

        const auto flBitmap = tlsf._flBitmap;
        const auto slBitmap = tlsf._slBitmap[flIndex];
        EXPECT_EQ(expectedFLBitmap, flBitmap);
        EXPECT_EQ(expectedSLBitmap, slBitmap);
    }


    TEST_F(ExternallyManagedTLSFTests, Ctor_SingleAllocation_FLBitmapIsSingleBit)
    { EXPECT_TRUE(std::has_single_bit(tlsf._flBitmap)); }


    TEST_F(ExternallyManagedTLSFTests, Ctor_SingleAllocation_SLBitmapHasOnlyOneNonZeroEntry)
    {
        size_t nonZeroEntry{ 0 };

        for (const auto slBitmap : tlsf._slBitmap)
        {
            if (slBitmap != 0)
            {
                ++nonZeroEntry;
            }
        }

        EXPECT_EQ(1, nonZeroEntry);
    }


    TEST_F(ExternallyManagedTLSFTests, Ctor_SingleAllocation_OnlySingleFreeListIsPopulated)
    {
        size_t nonNullFLCount{}, nonNullSLCount{};

        for (size_t i = 0; i < tlsf.FL_SIZE; ++i)
        {
            for (size_t j = 0; j < tlsf.SL_SIZE; ++j)
            {
                if (tlsf._freeList[i][j] != nullptr)
                {
                    nonNullFLCount++;
                    nonNullSLCount++;
                }
            }
        }

        EXPECT_EQ(1, nonNullFLCount);
        EXPECT_EQ(1, nonNullSLCount);
    }

    TEST_F(ExternallyManagedTLSFTests, Ctor_WritesAppropriateHeaderToBuffer)
    {
        TLSF<pmm::MemPolicy::External>::TLSFFreeNode* freeNode{};
        // While we can directly query the buffer(_buffer member variable), it is better to iterate and get the buffer
        // since a) there is only one TLSFFreeNode that is non-null and b) _buffer internal variable may get removed
        // due to its redundancy.
        for (const auto& flList : tlsf._freeList)
        {
            for (auto& slList : flList)
            {
                if (slList != nullptr)
                {
                    freeNode = slList;
                }
            }
        }

        ASSERT_NE(nullptr, freeNode);
        const auto header = TLSF<pmm::MemPolicy::External>::_getHeader(freeNode);

        EXPECT_EQ(tlsfSize, header->getSize());
        EXPECT_TRUE(header->isFree());
    }


    TEST_F(ExternallyManagedTLSFTests, MoveCtor_ClearsMovedTLSFsInternalBuffer)
    {
        [[maybe_unused]] const TLSF<pmm::MemPolicy::External> tlsf2 = std::move(tlsf);
        // NOLINT(bugprone-use-after-move)
        EXPECT_EQ(nullptr, tlsf._buffer);
    }


    TEST_F(ExternallyManagedTLSFTests, MoveCtor_MovesBufferIntoNewObject)
    {
        const auto initialPointer  = tlsf._buffer;
        const auto initialUsedSize = tlsf._usedSize;
        const auto initialSize     = tlsf._size;
        const auto initialFLMask   = tlsf._flBitmap;
        const auto initialSLMask   = tlsf._slBitmap;

        const TLSF<pmm::MemPolicy::External> tlsf2 = std::move(tlsf);
        EXPECT_EQ(initialPointer, tlsf2._buffer);
        EXPECT_EQ(initialUsedSize, tlsf2._usedSize);
        EXPECT_EQ(initialSize, tlsf2._size);
        EXPECT_EQ(initialFLMask, tlsf2._flBitmap);
        EXPECT_EQ(initialSLMask, tlsf2._slBitmap);
        // Since freelist is a raw array we need to compare it with a for loop
        static_assert(sizeof(tlsf._freeList) == sizeof(tlsf2._freeList));
        EXPECT_TRUE(std::memcmp(tlsf._freeList, tlsf2._freeList, sizeof(tlsf._freeList)) == 0);
    }


    TEST_F(ExternallyManagedTLSFTests, MoveAssign_ClearsMovedTLSF)
    {
        constexpr size_t size   = 256;
        uint8_t* internalBuffer = new uint8_t[size];

        [[maybe_unused]] TLSF<pmm::MemPolicy::External> tlsf2(internalBuffer, size);

        static_cast<void>(tlsf2 = std::move(tlsf));
        EXPECT_EQ(nullptr, tlsf._buffer);

        delete[] internalBuffer;
    }


    TEST_F(ExternallyManagedTLSFTests, MoveAssign_MovesBufferIntoNewObject)
    {
        constexpr size_t size   = 256;
        uint8_t* internalBuffer = new uint8_t[size];

        const auto initialPointer  = tlsf._buffer;
        const auto initialUsedSize = tlsf._usedSize;
        const auto initialSize     = tlsf._size;
        const auto initialFLMask   = tlsf._flBitmap;
        const auto initialSLMask   = tlsf._slBitmap;
        TLSF<pmm::MemPolicy::External> tlsf2(internalBuffer, size);

        tlsf2 = std::move(tlsf);

        EXPECT_EQ(initialPointer, tlsf2._buffer);
        EXPECT_EQ(initialPointer, tlsf2._buffer);
        EXPECT_EQ(initialUsedSize, tlsf2._usedSize);
        EXPECT_EQ(initialSize, tlsf2._size);
        EXPECT_EQ(initialFLMask, tlsf2._flBitmap);
        EXPECT_EQ(initialSLMask, tlsf2._slBitmap);
        static_assert(sizeof(tlsf._freeList) == sizeof(tlsf2._freeList));
        EXPECT_TRUE(std::memcmp(tlsf._freeList, tlsf2._freeList, sizeof(tlsf._freeList)) == 0);

        delete[] internalBuffer;
    }


    TEST_F(ExternallyManagedTLSFTests, MoveAssign_SelfAssignmentReturnsTheSameTLSF)
    {
        const auto initialAddress = reinterpret_cast<uintptr_t>(tlsf._buffer);
        const auto initialFLMask  = tlsf._flBitmap;
        const auto initialSLMask  = tlsf._slBitmap;
#ifdef __clang__
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wself-move"
#endif
#ifdef __GNUC__
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wself-move"
#endif
        tlsf = std::move(tlsf);
#ifdef __GNUC__
    #pragma GCC diagnostic pop
#endif
#if defined(__clang__)
    #pragma clang diagnostic pop
#endif

        EXPECT_EQ(initialAddress, reinterpret_cast<uintptr_t>(tlsf._buffer));
        EXPECT_EQ(initialFLMask, tlsf._flBitmap);
        EXPECT_EQ(initialSLMask, tlsf._slBitmap);
    }


    TEST_F(ExternallyManagedTLSFTests, MoveAssign_DeletingOriginalTLSFDoNotDeleteTheNewTLSFsMemory)
    {
        constexpr size_t size1 = 256, size2 = 512;
        uint8_t* internalBuffer1 = new uint8_t[size1];
        uint8_t* internalBuffer2 = new uint8_t[size2];

        TLSF<pmm::MemPolicy::External> tlsf2(internalBuffer1, size1);

        // The tlsf being moved is scoped
        {
            TLSF<pmm::MemPolicy::External> scopedTLSF(internalBuffer2, size2);
            tlsf2 = std::move(scopedTLSF);
        }
        EXPECT_NE(nullptr, tlsf2._buffer);

        // Write arbitrary data into the buffer
        // NOTE: i % 255 ensures that uint8_t does not overflow
        for (uint32_t i = 0; i < size2; ++i)
        {
            tlsf2._buffer[i] = i % 255;
        }

        // Read the value from buffer
        for (uint32_t i = 0; i < size2 / 4; i += 4)
        {
            EXPECT_EQ(i % 255, tlsf2._buffer[i]);
        }

        delete[] internalBuffer1;
        delete[] internalBuffer2;
    }


    TEST_P(ExternallyManagedTLSF_MappingInsertTests, ReturnsValidFLAndSLIndices)
    {
        const auto [size, expectedFl, expectedSl] = GetParam();
        const auto [fl, sl]                       = TLSF<pmm::MemPolicy::External>::_mappingInsert(size);
        EXPECT_EQ(expectedFl, fl);
        EXPECT_EQ(expectedSl, sl);
    }



    TEST_P(ExternallyManagedTLSF_MappingSearchTests, ReturnsValidFLAndSLIndices)
    {
        const auto [size, expectedFl, expectedSl] = GetParam();
        const auto [fl, sl]                       = TLSF<pmm::MemPolicy::External>::_mappingSearch(size);
        EXPECT_EQ(expectedFl, fl);
        EXPECT_EQ(expectedSl, sl);
    }


    TEST_F(ExternallyManagedTLSFTests, Malloc_NullsOutInitialBitmap)
    {
        // Store the initial FL bitmap
        const auto initialBitmap = tlsf._flBitmap;
        // Make an allocation
        static_cast<void>(tlsf.malloc(32));
        // Get the new bitmap
        const auto newBitmap = tlsf._flBitmap;

        // Ensure both are not equal
        EXPECT_NE(initialBitmap, newBitmap);

        // And together both bitmaps, if they don't have any equal bits
        // result should be zero
        // 0010 0000 & 1000 0000 = 0000 0000 (PASS)
        // 1010 0000 & 1000 0000 = 1000 0000 (FAIL)
        EXPECT_EQ(0, initialBitmap & newBitmap);
    }


    TEST_F(ExternallyManagedTLSFTests, Malloc_SingleAllocation_FLBitmapIsSingleBit)
    {
        static_cast<void>(tlsf.malloc(32));
        EXPECT_TRUE(std::has_single_bit(tlsf._flBitmap));
    }


    TEST_F(ExternallyManagedTLSFTests, Malloc_SingleAllocation_SLBitmapHasOnlyOneNonZeroEntry)
    {
        static_cast<void>(tlsf.malloc(32));
        size_t nonZeroEntries = 0;

        for (const auto mask : tlsf._slBitmap)
        {
            if (mask != 0)
            {
                nonZeroEntries++;
            }
        }

        EXPECT_EQ(1, nonZeroEntries);
    }


    TEST_F(ExternallyManagedTLSFTests, Malloc_SingleAllocation_OnlySingleFreeListIsPopulated)
    {
        static_cast<void>(tlsf.malloc(32));
        size_t nonNullEntries = 0;

        for (const auto& list : tlsf._freeList)
        {
            for (const auto& entry : list)
            {
                if (entry != nullptr)
                {
                    nonNullEntries++;
                }
            }
        }

        EXPECT_EQ(1, nonNullEntries);
    }


    TEST_F(ExternallyManagedTLSFTests, Malloc_SingleAllocation_FreeListIsUpdatedAfterAllocation)
    {
        // To check where the FL and SL entries in the free is updated
        // we can make 1 allocation and ensure that the entries are updated
        // from the initial location to the new location.
        size_t initialNonNullFL{}, initialNonNullSL{}, updatedNonNullFL{}, updatedNonNullSL{};

        // Gather initial indices
        for (size_t i = 0; i < tlsf.FL_SIZE; ++i)
        {
            for (size_t j = 0; j < tlsf.SL_SIZE; ++j)
            {
                if (tlsf._freeList[i][j] != nullptr)
                {
                    initialNonNullFL = i;
                    initialNonNullSL = j;
                }
            }
        }
        // Make an allocation
        static_cast<void>(tlsf.malloc(tlsfSize / 2));
        // Gather indices prior to allocation
        for (size_t i = 0; i < tlsf.FL_SIZE; ++i)
        {
            for (size_t j = 0; j < tlsf.SL_SIZE; ++j)
            {
                if (tlsf._freeList[i][j] != nullptr)
                {
                    updatedNonNullFL = i;
                    updatedNonNullSL = j;
                }
            }
        }
        // Check if they are unequal
        EXPECT_NE(initialNonNullFL, updatedNonNullFL);
        EXPECT_NE(initialNonNullSL, updatedNonNullSL);

        // We can also verify that the updated FL is always less than the initial one
        // since are using nearly half the 2_KB space, but this may fail if updated with
        // new parameters.
        EXPECT_GT(initialNonNullFL, updatedNonNullFL);
    }


    /// @test Verify that malloc write cleaves the remaining buffer and writes appropriate
    ///       header after allocation.
    TEST_F(ExternallyManagedTLSFTests, Malloc_WritesAppropriateHeaderToBuffer_AfterFirstAllocation)
    {
        using Header_t             = TLSF<pmm::MemPolicy::External>::Header;
        using Offset_t             = TLSF<pmm::MemPolicy::External>::HeaderOffsetType;
        constexpr size_t allocSize = 128;

        // Allocate some buffer and query the header for its size by walking backwards
        // with the memory address
        const auto bytes  = static_cast<uint8_t*>(tlsf.malloc(allocSize));
        const auto offset = reinterpret_cast<Offset_t*>(bytes - sizeof(Offset_t));
        auto allocHeader  = reinterpret_cast<Header_t*>(bytes - *offset);

        // Get the internal free node by iterating the freelist
        // Invariant: After first allocation there should only be 1 buffer in freelist.
        TLSF<pmm::MemPolicy::External>::TLSFFreeNode* freeNode{};
        for (const auto& flList : tlsf._freeList)
        {
            for (auto& slList : flList)
            {
                if (slList != nullptr)
                {
                    freeNode = slList;
                }
            }
        }

        ASSERT_NE(nullptr, freeNode);
        const auto freeHeader = TLSF<pmm::MemPolicy::External>::_getHeader(freeNode);

        // Then the size of the header must be totalsize - allocatedSize(this will not be actual size
        // requested by the user, due to padding and metadata requirements).
        EXPECT_EQ(tlsfSize - allocHeader->getSize(), freeHeader->getSize());
        EXPECT_TRUE(freeHeader->isFree());
    }


    /// Note: While the resize test uses two variables for holding old and resized memory address, it is not
    ///       recommended for production since that can lead to dangling pointers and memory corruptions
    ///       (if data is written to it).

    /// @test Verify that when trying to resizing to the same size, FL and SL bitmasks doesn't update.
    TEST_F(ExternallyManagedTLSFTests, Resize_SameSizeDoesNotUpdateFLAndSLBitmaps)
    {
        constexpr auto oldSize = 1_KB, newSize = 1_KB;
        // Allocate initial buffer
        const auto mem = tlsf.malloc(oldSize);
        // Get the FL and SL bitmasks
        const auto oldFL = tlsf._flBitmap;
        const auto oldSL = tlsf._slBitmap;
        // Resize the buffer
        [[maybe_unused]] const auto resized = tlsf.resize(mem, oldSize, newSize);

        EXPECT_EQ(oldFL, tlsf._flBitmap);
        EXPECT_EQ(oldSL, tlsf._slBitmap);
    }


    /// @test Verify that when resizing a buffer to a smaller size with the size difference
    ///       smaller than split threshold, does not update the fl and sl bitmasks.
    TEST_F(ExternallyManagedTLSFTests,
           Resize_ToSmallerSize_SizeDiffSmallerThanSplitThreshold_DoesNotUpdateFLAndSLBitmaps)
    {
        constexpr auto oldSize = 1_KB, newSize = 1_KB - (TLSF<pmm::MemPolicy::External>::SPLIT_SIZE_THRESHOLD - 1);
        // Allocate initial buffer
        const auto mem = tlsf.malloc(oldSize);
        // Get the FL and SL bitmasks
        const auto oldFL = tlsf._flBitmap;
        const auto oldSL = tlsf._slBitmap;
        // Resize the buffer
        [[maybe_unused]] const auto resized = tlsf.resize(mem, oldSize, newSize);

        EXPECT_EQ(oldFL, tlsf._flBitmap);
        EXPECT_EQ(oldSL, tlsf._slBitmap);
    }


    /// @test Verify that when resizing a buffer to a smaller size with the size difference
    ///       equalling split threshold, updates the fl and sl bitmasks.
    TEST_F(ExternallyManagedTLSFTests, Resize_ToSmallerSize_SizeDiffEqualToSplitThreshold_UpdatesFLAndSLBitmaps)
    {
        constexpr auto oldSize = 1_KB, newSize = 1_KB - (TLSF<pmm::MemPolicy::External>::SPLIT_SIZE_THRESHOLD);
        // Allocate initial buffer
        const auto mem = tlsf.malloc(oldSize);
        // Get the FL and SL bitmasks
        const auto oldFL = tlsf._flBitmap;
        const auto oldSL = tlsf._slBitmap;
        // Resize the buffer
        [[maybe_unused]] const auto resized = tlsf.resize(mem, oldSize, newSize);

        EXPECT_NE(oldFL, tlsf._flBitmap);
        EXPECT_NE(oldSL, tlsf._slBitmap);
    }


    /// @test Verify that when resizing a buffer to a smaller size with the size difference
    ///       greater than split threshold, updates the fl and sl bitmasks.
    TEST_F(ExternallyManagedTLSFTests, Resize_ToSmallerSize_SizeDiffGreaterThanSplitThreshold_UpdatesFLAndSLBitmaps)
    {
        constexpr auto oldSize = 1_KB, newSize = 1_KB - (TLSF<pmm::MemPolicy::External>::SPLIT_SIZE_THRESHOLD + 1);
        // Allocate initial buffer
        const auto mem = tlsf.malloc(oldSize);
        // Get the FL and SL bitmasks
        const auto oldFL = tlsf._flBitmap;
        const auto oldSL = tlsf._slBitmap;
        // Resize the buffer
        [[maybe_unused]] const auto resized = tlsf.resize(mem, oldSize, newSize);

        EXPECT_NE(oldFL, tlsf._flBitmap);
        EXPECT_NE(oldSL, tlsf._slBitmap);
    }


    /// @test Verify that when resizing a buffer to a larger size updates the fl and sl masks.
    TEST_F(ExternallyManagedTLSFTests, Resize_NonLatestAllocation_LargerSizeUpdatesFLAndSLBitmaps)
    {
        constexpr auto oldSize = 1_KB, newSize = 5_KB;
        // Allocate initial buffer
        const auto mem = tlsf.malloc(oldSize);
        static_cast<void>(tlsf.malloc(512)); // Allocation to make resize non-latest
        // Get the FL and SL bitmasks
        const auto oldFL = tlsf._flBitmap;
        const auto oldSL = tlsf._slBitmap;
        // Resize the buffer
        [[maybe_unused]] const auto resized = tlsf.resize(mem, oldSize, newSize);

        EXPECT_NE(oldFL, tlsf._flBitmap);
        EXPECT_NE(oldSL, tlsf._slBitmap);
    }


    /// @test Verify that when resizing a buffer to a larger size updates the fl and sl masks.
    TEST_F(ExternallyManagedTLSFTests, Resize_LatestAllocation_LargerSizeUpdatesFLAndSLBitmaps)
    {
        // NOTE: The allocation difference must be large enough to ensure that after cleaving
        //       the allocation doesn't get store in the same buckets.
        constexpr auto oldSize = 500_KB, newSize = 1_MB;
        // Allocate initial buffer
        const auto mem = tlsf.malloc(oldSize);
        // Get the FL and SL bitmasks
        const auto oldFL = tlsf._flBitmap;
        const auto oldSL = tlsf._slBitmap;
        // Resize the buffer
        [[maybe_unused]] const auto resized = tlsf.resize(mem, oldSize, newSize);

        EXPECT_NE(oldFL, tlsf._flBitmap);
        EXPECT_NE(oldSL, tlsf._slBitmap);
    }


    TEST_F(ExternallyManagedTLSFTests, Clear_ResetsFLAndSLBitmaps)
    {
        // Store the initial FL and SL bitmasks
        const auto oldFL = tlsf._flBitmap;
        const auto oldSL = tlsf._slBitmap;

        // Make some allocations and free
        [[maybe_unused]] const auto mem1 = tlsf.malloc(1_KB);
        [[maybe_unused]] const auto mem2 = tlsf.malloc(11_KB);
        tlsf.mfree(mem1);
        [[maybe_unused]] const auto mem3 = tlsf.malloc(15_KB);
        [[maybe_unused]] const auto mem4 = tlsf.malloc(2_KB);
        [[maybe_unused]] const auto mem5 = tlsf.malloc(2_KB);
        tlsf.mfree(mem4);

        // Clear tlsf
        tlsf.clear();

        EXPECT_EQ(oldFL, tlsf._flBitmap);
        EXPECT_EQ(oldSL, tlsf._slBitmap);
    }



    TEST_F(ExternallyManagedTLSFTests, Clear_ResetsFreeList)
    {
        // Store initial state
        auto oldFreeListSize                                      = 0;
        auto newFreeListSize                                      = 0;
        TLSF<pmm::MemPolicy::External>::TLSFFreeNode* oldFreeNode = nullptr;
        TLSF<pmm::MemPolicy::External>::TLSFFreeNode* newFreeNode = nullptr;

        for (size_t i = 0; i < TLSF<pmm::MemPolicy::External>::FL_SIZE; ++i)
        {
            for (size_t j = 0; j < TLSF<pmm::MemPolicy::External>::SL_SIZE; ++j)
            {
                if (tlsf._freeList[i][j] != nullptr)
                {
                    ++oldFreeListSize;
                    oldFreeNode = tlsf._freeList[i][j];
                }
            }
        }

        // Make some allocations and free
        [[maybe_unused]] const auto mem1 = tlsf.malloc(1_KB);
        [[maybe_unused]] const auto mem2 = tlsf.malloc(11_KB);
        tlsf.mfree(mem1);
        [[maybe_unused]] const auto mem3 = tlsf.malloc(15_KB);
        [[maybe_unused]] const auto mem4 = tlsf.malloc(2_KB);
        [[maybe_unused]] const auto mem5 = tlsf.malloc(2_KB);
        tlsf.mfree(mem4);

        // Clear tlsf
        tlsf.clear();

        // Query the state again
        for (size_t i = 0; i < TLSF<pmm::MemPolicy::External>::FL_SIZE; ++i)
        {
            for (size_t j = 0; j < TLSF<pmm::MemPolicy::External>::SL_SIZE; ++j)
            {
                if (tlsf._freeList[i][j] != nullptr)
                {
                    ++newFreeListSize;
                    newFreeNode = tlsf._freeList[i][j];
                }
            }
        }

        EXPECT_EQ(1, newFreeListSize);
        EXPECT_EQ(oldFreeListSize, newFreeListSize);
        EXPECT_EQ(oldFreeNode, newFreeNode);
    }

} // namespace pmm
