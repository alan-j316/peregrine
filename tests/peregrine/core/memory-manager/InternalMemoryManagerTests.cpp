/**
 * @file InternalMemoryManagerTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: October 29, 2026
 *
 * @brief Verify memory manager with internal memory management policy.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include "Utils.h"

#include <gtest/gtest.h>
#include <peregrine/Peregrine.h>


/// Test Setup
namespace
{

    using namespace pmm::constants;
    class InternalMemoryManagerTests: public testing::Test
    {
    public:
        static constexpr size_t SIZE = 100_MB;
        pmm::MemoryManager<> manager{ SIZE };
    };

} // namespace



/// +---------------------------------------------------------------------------------------+
/// |                               ARENA TESTS                                             |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerTests, CreateArena_CanAllocateBuffer)
{
    auto arena        = manager.createLocalArena(1_KB);
    const auto buffer = arena.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateSafeLocalArena_CanAllocateBuffer)
{
    auto arena        = manager.createSafeLocalArena(1_KB);
    const auto buffer = arena.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateMTArena_CanAllocateBuffer)
{
    auto arena        = manager.createMTArena(1_KB);
    const auto buffer = arena.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateSafeMTArena_CanAllocateBuffer)
{
    auto arena        = manager.createSafeMTArena(1_KB);
    const auto buffer = arena.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByLocalArena)
{
    // For verifying free we allocate a large arena, free it
    // and try to allocate another arena that is near the memory buffer size.
    auto arena = manager.createLocalArena(40_MB);
    manager.free(arena);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newArena  = manager.createLocalArena(45_MB);
    const auto ptr = newArena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeLocalArena)
{
    // For verifying free we allocate a large arena, free it
    // and try to allocate another arena that is near the memory buffer size.
    auto arena = manager.createSafeLocalArena(40_MB);
    manager.free(arena);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newArena  = manager.createSafeLocalArena(45_MB);
    const auto ptr = newArena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByMTArena)
{
    // For verifying free we allocate a large arena, free it
    // and try to allocate another arena that is near the memory buffer size.
    auto arena = manager.createMTArena(40_MB);
    manager.free(arena);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newArena  = manager.createMTArena(45_MB);
    const auto ptr = newArena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeMTArena)
{
    // For verifying free we allocate a large arena, free it
    // and try to allocate another arena that is near the memory buffer size.
    auto arena = manager.createSafeMTArena(40_MB);
    manager.free(arena);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newArena  = manager.createSafeMTArena(45_MB);
    const auto ptr = newArena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}



TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByLocalArena)
{
    auto arena        = manager.createLocalArena(40_MB);
    const auto result = manager.resize(arena, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_LocalArena_UpdatesTelemetry)
{
    auto arena = manager.createLocalArena(40_MB);
    manager.resize(arena, 20_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(20_MB, telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByLocalArena)
{
    auto arena        = manager.createLocalArena(40_MB);
    const auto result = manager.resize(arena, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_LocalArena_DoesNotUpdateTelemetry)
{
    auto arena = manager.createLocalArena(40_MB);
    static_cast<void>(arena.malloc(1_KB));
    static_cast<void>(arena.malloc(1_KB, 128));
    static_cast<void>(arena.malloc(1_KB));
    const auto oldTelemetry = arena.getTelemetry();

    manager.resize(arena, 40_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getPeakUsage(), telemetry.getPeakUsage());
    EXPECT_EQ(oldTelemetry.getMinUsage(), telemetry.getMinUsage());
    EXPECT_EQ(oldTelemetry.getTotalPadding(), telemetry.getTotalPadding());
    EXPECT_EQ(oldTelemetry.getFreeSize(), telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByLocalArena)
{
    auto arena        = manager.createLocalArena(40_MB);
    const auto result = manager.resize(arena, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_LocalArena_UpdatesTelemetry)
{
    auto arena = manager.createLocalArena(40_MB);
    manager.resize(arena, 50_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(50_MB, telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeLocalArena)
{
    auto arena        = manager.createSafeLocalArena(40_MB);
    const auto result = manager.resize(arena, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeLocalArena_UpdatesTelemetry)
{
    auto arena = manager.createSafeLocalArena(40_MB);
    manager.resize(arena, 20_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(20_MB, telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeLocalArena)
{
    auto arena        = manager.createSafeLocalArena(40_MB);
    const auto result = manager.resize(arena, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeLocalArena_DoesNotUpdateTelemetry)
{
    auto arena = manager.createSafeLocalArena(40_MB);
    static_cast<void>(arena.malloc(1_KB));
    static_cast<void>(arena.malloc(1_KB, 128));
    static_cast<void>(arena.malloc(1_KB));
    const auto oldTelemetry = arena.getTelemetry();

    manager.resize(arena, 40_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getPeakUsage(), telemetry.getPeakUsage());
    EXPECT_EQ(oldTelemetry.getMinUsage(), telemetry.getMinUsage());
    EXPECT_EQ(oldTelemetry.getTotalPadding(), telemetry.getTotalPadding());
    EXPECT_EQ(oldTelemetry.getFreeSize(), telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeLocalArena)
{
    auto arena        = manager.createSafeLocalArena(40_MB);
    const auto result = manager.resize(arena, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeLocalArena_UpdatesTelemetry)
{
    auto arena = manager.createSafeLocalArena(40_MB);
    manager.resize(arena, 50_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(50_MB, telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByMTArena)
{
    auto arena        = manager.createMTArena(40_MB);
    const auto result = manager.resize(arena, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_MTArena_UpdatesTelemetry)
{
    auto arena = manager.createMTArena(40_MB);
    manager.resize(arena, 20_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(20_MB, telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByMTArena)
{
    auto arena        = manager.createMTArena(40_MB);
    const auto result = manager.resize(arena, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_MTArena_DoesNotUpdateTelemetry)
{
    auto arena = manager.createMTArena(40_MB);
    static_cast<void>(arena.malloc(1_KB));
    static_cast<void>(arena.malloc(1_KB, 128));
    static_cast<void>(arena.malloc(1_KB));
    const auto oldTelemetry = arena.getTelemetry();

    manager.resize(arena, 40_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getPeakUsage(), telemetry.getPeakUsage());
    EXPECT_EQ(oldTelemetry.getMinUsage(), telemetry.getMinUsage());
    EXPECT_EQ(oldTelemetry.getTotalPadding(), telemetry.getTotalPadding());
    EXPECT_EQ(oldTelemetry.getFreeSize(), telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByMTArena)
{
    auto arena        = manager.createMTArena(40_MB);
    const auto result = manager.resize(arena, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_MTArena_UpdatesTelemetry)
{
    auto arena = manager.createMTArena(40_MB);
    manager.resize(arena, 50_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(50_MB, telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeMTArena)
{
    auto arena        = manager.createSafeMTArena(40_MB);
    const auto result = manager.resize(arena, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeMTArena_UpdatesTelemetry)
{
    auto arena = manager.createSafeMTArena(40_MB);
    manager.resize(arena, 20_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(20_MB, telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeMTArena)
{
    auto arena        = manager.createSafeMTArena(40_MB);
    const auto result = manager.resize(arena, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeMTArena_DoesNotUpdateTelemetry)
{
    auto arena = manager.createSafeMTArena(40_MB);
    static_cast<void>(arena.malloc(1_KB));
    static_cast<void>(arena.malloc(1_KB, 128));
    static_cast<void>(arena.malloc(1_KB));
    const auto oldTelemetry = arena.getTelemetry();

    manager.resize(arena, 40_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getPeakUsage(), telemetry.getPeakUsage());
    EXPECT_EQ(oldTelemetry.getMinUsage(), telemetry.getMinUsage());
    EXPECT_EQ(oldTelemetry.getTotalPadding(), telemetry.getTotalPadding());
    EXPECT_EQ(oldTelemetry.getFreeSize(), telemetry.getFreeSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeMTArena)
{
    auto arena        = manager.createSafeMTArena(40_MB);
    const auto result = manager.resize(arena, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = arena.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeMTArena_UpdatesTelemetry)
{
    auto arena = manager.createSafeMTArena(40_MB);
    manager.resize(arena, 50_MB);
    const auto telemetry = arena.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(0, telemetry.getPeakUsage());
    EXPECT_EQ(0, telemetry.getTotalPadding());
    EXPECT_EQ(50_MB, telemetry.getFreeSize());
}



/// +---------------------------------------------------------------------------------------+
/// |                                  STACK TESTS                                          |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerTests, CreateStack_CanAllocateBuffer)
{
    auto stack        = manager.createLocalStack(1_KB);
    const auto buffer = stack.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateSafeLocalStack_CanAllocateBuffer)
{
    auto stack        = manager.createSafeLocalStack(1_KB);
    const auto buffer = stack.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateMTStack_CanAllocateBuffer)
{
    auto stack        = manager.createMTStack(1_KB);
    const auto buffer = stack.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateSafeMTStack_CanAllocateBuffer)
{
    auto stack        = manager.createSafeMTStack(1_KB);
    const auto buffer = stack.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByLocalStack)
{
    // For verifying free we allocate a large stack, free it
    // and try to allocate another stack that is near the memory buffer size.
    auto stack = manager.createLocalStack(40_MB);
    manager.free(stack);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newStack  = manager.createLocalStack(45_MB);
    const auto ptr = newStack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeLocalStack)
{
    // For verifying free we allocate a large stack, free it
    // and try to allocate another stack that is near the memory buffer size.
    auto stack = manager.createSafeLocalStack(40_MB);
    manager.free(stack);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newStack  = manager.createSafeLocalStack(45_MB);
    const auto ptr = newStack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByMTStack)
{
    // For verifying free we allocate a large stack, free it
    // and try to allocate another stack that is near the memory buffer size.
    auto stack = manager.createMTStack(40_MB);
    manager.free(stack);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newStack  = manager.createMTStack(45_MB);
    const auto ptr = newStack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeMTStack)
{
    // For verifying free we allocate a large stack, free it
    // and try to allocate another stack that is near the memory buffer size.
    auto stack = manager.createSafeMTStack(40_MB);
    manager.free(stack);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newStack  = manager.createSafeMTStack(45_MB);
    const auto ptr = newStack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}




TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByLocalStack)
{
    auto stack        = manager.createLocalStack(40_MB);
    const auto result = manager.resize(stack, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_LocalStack_UpdatesTelemetry)
{
    auto stack = manager.createLocalStack(40_MB);
    manager.resize(stack, 20_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(20_MB, telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByLocalStack)
{
    auto stack        = manager.createLocalStack(40_MB);
    const auto result = manager.resize(stack, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_LocalStack_DoesNotUpdateTelemetry)
{
    auto stack = manager.createLocalStack(40_MB);
    static_cast<void>(stack.malloc(1_KB));
    static_cast<void>(stack.malloc(1_KB, 128));
    static_cast<void>(stack.malloc(1_KB));
    const auto oldTelemetry = stack.getTelemetry();

    manager.resize(stack, 40_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(oldTelemetry.getCurrentMemoryUsage(), telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(oldTelemetry.getPeakMemoryUsage(), telemetry.getPeakMemoryUsage());
    EXPECT_EQ(oldTelemetry.getCurrentPadding(), telemetry.getCurrentPadding());
    EXPECT_EQ(oldTelemetry.getTotalUsage(), telemetry.getTotalUsage());
    EXPECT_EQ(oldTelemetry.getStackSize(), telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByLocalStack)
{
    auto stack        = manager.createLocalStack(40_MB);
    const auto result = manager.resize(stack, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_LocalStack_UpdatesTelemetry)
{
    auto stack = manager.createLocalStack(40_MB);
    manager.resize(stack, 50_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(50_MB, telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeLocalStack)
{
    auto stack        = manager.createSafeLocalStack(40_MB);
    const auto result = manager.resize(stack, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeLocalStack_UpdatesTelemetry)
{
    auto stack = manager.createSafeLocalStack(40_MB);
    manager.resize(stack, 20_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(20_MB, telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeLocalStack)
{
    auto stack        = manager.createSafeLocalStack(40_MB);
    const auto result = manager.resize(stack, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeLocalStack_DoesNotUpdateTelemetry)
{
    auto stack = manager.createSafeLocalStack(40_MB);
    static_cast<void>(stack.malloc(1_KB));
    static_cast<void>(stack.malloc(1_KB, 128));
    static_cast<void>(stack.malloc(1_KB));
    const auto oldTelemetry = stack.getTelemetry();

    manager.resize(stack, 40_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(oldTelemetry.getCurrentMemoryUsage(), telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(oldTelemetry.getPeakMemoryUsage(), telemetry.getPeakMemoryUsage());
    EXPECT_EQ(oldTelemetry.getCurrentPadding(), telemetry.getCurrentPadding());
    EXPECT_EQ(oldTelemetry.getTotalUsage(), telemetry.getTotalUsage());
    EXPECT_EQ(oldTelemetry.getStackSize(), telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeLocalStack)
{
    auto stack        = manager.createSafeLocalStack(40_MB);
    const auto result = manager.resize(stack, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeLocalStack_UpdatesTelemetry)
{
    auto stack = manager.createSafeLocalStack(40_MB);
    manager.resize(stack, 50_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(50_MB, telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByMTStack)
{
    auto stack        = manager.createMTStack(40_MB);
    const auto result = manager.resize(stack, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_MTStack_UpdatesTelemetry)
{
    auto stack = manager.createMTStack(40_MB);
    manager.resize(stack, 20_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(20_MB, telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByMTStack)
{
    auto stack        = manager.createMTStack(40_MB);
    const auto result = manager.resize(stack, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_MTStack_DoesNotUpdateTelemetry)
{
    auto stack = manager.createMTStack(40_MB);
    static_cast<void>(stack.malloc(1_KB));
    static_cast<void>(stack.malloc(1_KB, 128));
    static_cast<void>(stack.malloc(1_KB));
    const auto oldTelemetry = stack.getTelemetry();

    manager.resize(stack, 40_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(oldTelemetry.getCurrentMemoryUsage(), telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(oldTelemetry.getPeakMemoryUsage(), telemetry.getPeakMemoryUsage());
    EXPECT_EQ(oldTelemetry.getCurrentPadding(), telemetry.getCurrentPadding());
    EXPECT_EQ(oldTelemetry.getTotalUsage(), telemetry.getTotalUsage());
    EXPECT_EQ(oldTelemetry.getStackSize(), telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByMTStack)
{
    auto stack        = manager.createMTStack(40_MB);
    const auto result = manager.resize(stack, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_MTStack_UpdatesTelemetry)
{
    auto stack = manager.createMTStack(40_MB);
    manager.resize(stack, 50_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(50_MB, telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeMTStack)
{
    auto stack        = manager.createSafeMTStack(40_MB);
    const auto result = manager.resize(stack, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeMTStack_UpdatesTelemetry)
{
    auto stack = manager.createSafeMTStack(40_MB);
    manager.resize(stack, 20_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(20_MB, telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeMTStack)
{
    auto stack        = manager.createSafeMTStack(40_MB);
    const auto result = manager.resize(stack, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeMTStack_DoesNotUpdateTelemetry)
{
    auto stack = manager.createSafeMTStack(40_MB);
    static_cast<void>(stack.malloc(1_KB));
    static_cast<void>(stack.malloc(1_KB, 128));
    static_cast<void>(stack.malloc(1_KB));
    const auto oldTelemetry = stack.getTelemetry();

    manager.resize(stack, 40_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(oldTelemetry.getCurrentMemoryUsage(), telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(oldTelemetry.getPeakMemoryUsage(), telemetry.getPeakMemoryUsage());
    EXPECT_EQ(oldTelemetry.getCurrentPadding(), telemetry.getCurrentPadding());
    EXPECT_EQ(oldTelemetry.getTotalUsage(), telemetry.getTotalUsage());
    EXPECT_EQ(oldTelemetry.getStackSize(), telemetry.getStackSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeMTStack)
{
    auto stack        = manager.createSafeMTStack(40_MB);
    const auto result = manager.resize(stack, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = stack.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeMTStack_UpdatesTelemetry)
{
    auto stack = manager.createSafeMTStack(40_MB);
    manager.resize(stack, 50_MB);
    const auto telemetry = stack.getTelemetry();
    EXPECT_EQ(0, telemetry.getCurrentMemoryUsage());
    EXPECT_EQ(0, telemetry.getPeakMemoryUsage());
    EXPECT_EQ(0, telemetry.getCurrentPadding());
    EXPECT_EQ(0, telemetry.getTotalUsage());
    EXPECT_EQ(50_MB, telemetry.getStackSize());
}



/// +---------------------------------------------------------------------------------------+
/// |                                  POOL TESTS                                           |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerTests, CreateLocalPool_CanAllocateBuffer)
{
    auto pool         = manager.createLocalPool(100, sizeof(Vec4), alignof(Vec4));
    const auto buffer = pool.malloc();
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, sizeof(Vec4));
}


TEST_F(InternalMemoryManagerTests, CreateLocalPool_CanAllocateMaximumNumberOfElements)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createLocalPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = pool.malloc();
        EXPECT_NE(nullptr, buffer);
    }
}

TEST_F(InternalMemoryManagerTests, CreateLocalPool_AllocationsAreAlignedToCustomAlignment)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createLocalPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = static_cast<uint8_t*>(pool.malloc());
        EXPECT_EQ(0, reinterpret_cast<uintptr_t>(buffer) % alignof(Vec4));
    }
}


TEST_F(InternalMemoryManagerTests, CreateSafeLocalPool_CanAllocateBuffer)
{
    auto pool         = manager.createSafeLocalPool(100, sizeof(Vec4), alignof(Vec4));
    const auto buffer = pool.malloc();
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, sizeof(Vec4));
}


TEST_F(InternalMemoryManagerTests, CreateSafeLocalPool_CanAllocateMaximumNumberOfElements)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createSafeLocalPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = pool.malloc();
        EXPECT_NE(nullptr, buffer);
    }
}


TEST_F(InternalMemoryManagerTests, CreateSafeLocalPool_AllocationsAreAlignedToCustomAlignment)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createSafeLocalPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = static_cast<uint8_t*>(pool.malloc());
        EXPECT_EQ(0, reinterpret_cast<uintptr_t>(buffer) % alignof(Vec4));
    }
}


TEST_F(InternalMemoryManagerTests, CreateMTPool_CanAllocateBuffer)
{
    auto pool         = manager.createMTPool(100, sizeof(Vec4), alignof(Vec4));
    const auto buffer = pool.malloc();
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, sizeof(Vec4));
}


TEST_F(InternalMemoryManagerTests, CreateMTPool_CanAllocateMaximumNumberOfElements)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createMTPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = pool.malloc();
        EXPECT_NE(nullptr, buffer);
    }
}


TEST_F(InternalMemoryManagerTests, CreateMTPool_AllocationsAreAlignedToCustomAlignment)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createMTPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = static_cast<uint8_t*>(pool.malloc());
        EXPECT_EQ(0, reinterpret_cast<uintptr_t>(buffer) % alignof(Vec4));
    }
}


TEST_F(InternalMemoryManagerTests, CreateSafeMTPool_CanAllocateBuffer)
{
    auto pool         = manager.createSafeMTPool(100, sizeof(Vec4), alignof(Vec4));
    const auto buffer = pool.malloc();
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, sizeof(Vec4));
}

TEST_F(InternalMemoryManagerTests, CreateSafeMTPool_CanAllocateMaximumNumberOfElements)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createSafeMTPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = pool.malloc();
        EXPECT_NE(nullptr, buffer);
    }
}


TEST_F(InternalMemoryManagerTests, CreateSafeMTPool_AllocationsAreAlignedToCustomAlignment)
{
    constexpr auto maxAlloc = 100;
    auto pool               = manager.createSafeMTPool(maxAlloc, sizeof(Vec4), alignof(Vec4));
    for (size_t i = 0; i < maxAlloc; ++i)
    {
        const auto buffer = static_cast<uint8_t*>(pool.malloc());
        EXPECT_EQ(0, reinterpret_cast<uintptr_t>(buffer) % alignof(Vec4));
    }
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByLocalPool)
{
    // For verifying free we allocate a large pool, free it
    // and try to allocate another pool that is near the memory buffer size.
    auto pool = manager.createLocalPool(40, 1_MB);
    manager.free(pool);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newPool   = manager.createLocalPool(45, 1_MB);
    const auto ptr = newPool.malloc();
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeLocalPool)
{
    // For verifying free we allocate a large pool, free it
    // and try to allocate another pool that is near the memory buffer size.
    auto pool = manager.createSafeLocalPool(40, 1_MB);
    manager.free(pool);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newPool   = manager.createSafeLocalPool(45, 1_MB);
    const auto ptr = newPool.malloc();
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByMTPool)
{
    // For verifying free we allocate a large pool, free it
    // and try to allocate another pool that is near the memory buffer size.
    auto pool = manager.createMTPool(40, 1_MB);
    manager.free(pool);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newPool   = manager.createMTPool(45, 1_MB);
    const auto ptr = newPool.malloc();
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeMTPool)
{
    // For verifying free we allocate a large pool, free it
    // and try to allocate another pool that is near the memory buffer size.
    auto pool = manager.createSafeMTPool(40, 1_MB);
    manager.free(pool);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk, and it shouldn't be a nulltpr.
    auto newPool   = manager.createSafeMTPool(45, 1_MB);
    const auto ptr = newPool.malloc();
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByLocalPool)
{
    constexpr auto newCapacity(1000);
    auto pool         = manager.createLocalPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_LocalPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(1000);
    auto pool = manager.createLocalPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByLocalPool)
{
    constexpr auto newCapacity(4000);
    auto pool         = manager.createLocalPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 1_KB, 128);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_LocalPool_DoesNotUpdatesTelemetry)
{
    constexpr auto newCapacity(4000);
    auto pool = manager.createLocalPool(4000, 1_KB, 128);
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    const auto oldTelemetry = pool.getTelemetry();

    manager.resize(pool, newCapacity, 1_KB, 128);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getChunkSize(), telemetry.getChunkSize());
    EXPECT_EQ(oldTelemetry.getPadding(), telemetry.getPadding());
    EXPECT_EQ(oldTelemetry.getWastedSize(), telemetry.getWastedSize());
    EXPECT_EQ(oldTelemetry.getPoolSize(), telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByLocalPool)
{
    constexpr auto newCapacity(5000);
    auto pool         = manager.createLocalPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_LocalPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(5000);
    auto pool = manager.createLocalPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeLocalPool)
{
    constexpr auto newCapacity(1000);
    auto pool         = manager.createSafeLocalPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeLocalPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(1000);
    auto pool = manager.createSafeLocalPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeLocalPool)
{
    constexpr auto newCapacity(4000);
    auto pool         = manager.createSafeLocalPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 1_KB, 128);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeLocalPool_DoesNotUpdatesTelemetry)
{
    constexpr auto newCapacity(4000);
    auto pool = manager.createSafeLocalPool(4000, 1_KB, 128);
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    const auto oldTelemetry = pool.getTelemetry();

    manager.resize(pool, newCapacity, 1_KB, 128);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getChunkSize(), telemetry.getChunkSize());
    EXPECT_EQ(oldTelemetry.getPadding(), telemetry.getPadding());
    EXPECT_EQ(oldTelemetry.getWastedSize(), telemetry.getWastedSize());
    EXPECT_EQ(oldTelemetry.getPoolSize(), telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeLocalPool)
{
    constexpr auto newCapacity(5000);
    auto pool         = manager.createSafeLocalPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeLocalPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(5000);
    auto pool = manager.createSafeLocalPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}



TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByMTPool)
{
    constexpr auto newCapacity(1000);
    auto pool         = manager.createMTPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_MTPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(1000);
    auto pool = manager.createMTPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByMTPool)
{
    constexpr auto newCapacity(4000);
    auto pool         = manager.createMTPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 1_KB, 128);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_MTPool_DoesNotUpdatesTelemetry)
{
    constexpr auto newCapacity(4000);
    auto pool = manager.createMTPool(4000, 1_KB, 128);
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    const auto oldTelemetry = pool.getTelemetry();

    manager.resize(pool, newCapacity, 1_KB, 128);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getChunkSize(), telemetry.getChunkSize());
    EXPECT_EQ(oldTelemetry.getPadding(), telemetry.getPadding());
    EXPECT_EQ(oldTelemetry.getWastedSize(), telemetry.getWastedSize());
    EXPECT_EQ(oldTelemetry.getPoolSize(), telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByMTPool)
{
    constexpr auto newCapacity(5000);
    auto pool         = manager.createMTPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_MTPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(5000);
    auto pool = manager.createMTPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeMTPool)
{
    constexpr auto newCapacity(1000);
    auto pool         = manager.createSafeMTPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeMTPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(1000);
    auto pool = manager.createSafeMTPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeMTPool)
{
    constexpr auto newCapacity(4000);
    auto pool         = manager.createSafeMTPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 1_KB, 128);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeMTPool_DoesNotUpdatesTelemetry)
{
    constexpr auto newCapacity(4000);
    auto pool = manager.createSafeMTPool(4000, 1_KB, 128);
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    static_cast<void>(pool.malloc());
    const auto oldTelemetry = pool.getTelemetry();

    manager.resize(pool, newCapacity, 1_KB, 128);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(oldTelemetry.getUsedSize(), telemetry.getUsedSize());
    EXPECT_EQ(oldTelemetry.getChunkSize(), telemetry.getChunkSize());
    EXPECT_EQ(oldTelemetry.getPadding(), telemetry.getPadding());
    EXPECT_EQ(oldTelemetry.getWastedSize(), telemetry.getWastedSize());
    EXPECT_EQ(oldTelemetry.getPoolSize(), telemetry.getPoolSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeMTPool)
{
    constexpr auto newCapacity(5000);
    auto pool         = manager.createSafeMTPool(4000, 1_KB, 128);
    const auto result = manager.resize(pool, newCapacity, 2_KB, 16);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    for (uint32_t i{ 0 }; i < newCapacity; ++i)
    {
        const auto ptr = pool.malloc();
        EXPECT_NE(nullptr, ptr);
    }
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeMTPool_UpdatesTelemetry)
{
    constexpr auto newCapacity(5000);
    auto pool = manager.createSafeMTPool(4000, 1_KB, 128);
    manager.resize(pool, newCapacity, 2_KB, 16);
    const auto telemetry = pool.getTelemetry();
    EXPECT_EQ(0, telemetry.getUsedSize());
    EXPECT_EQ(2_KB, telemetry.getChunkSize());
    EXPECT_EQ(0, telemetry.getPadding());
    EXPECT_EQ(0, telemetry.getWastedSize());
    EXPECT_EQ(newCapacity * 2_KB, telemetry.getPoolSize());
}



/// +---------------------------------------------------------------------------------------+
/// |                                   TLSF TESTS                                          |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerTests, CreateTLSF_CanAllocateBuffer)
{
    auto tlsf         = manager.createLocalTLSF(1_KB);
    const auto buffer = tlsf.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateSafeLocalTLSF_CanAllocateBuffer)
{
    auto tlsf         = manager.createSafeLocalTLSF(1_KB);
    const auto buffer = tlsf.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateMTTLSF_CanAllocateBuffer)
{
    auto tlsf         = manager.createMTTLSF(1_KB);
    const auto buffer = tlsf.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, CreateSafeMTTLSF_CanAllocateBuffer)
{
    auto tlsf         = manager.createSafeMTTLSF(1_KB);
    const auto buffer = tlsf.malloc(64);
    EXPECT_NE(nullptr, buffer);
    // Ensure the memory copy completes successfully without segfault.
    memset(buffer, 12, 64);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByLocalTLSF)
{
    // For verifying free we allocate a large tlsf, free it
    // and try to allocate another tlsf that is near the memory buffer size.
    auto tlsf = manager.createLocalTLSF(40_MB);
    manager.free(tlsf);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newTLSF   = manager.createLocalTLSF(45_MB);
    const auto ptr = newTLSF.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeLocalTLSF)
{
    // For verifying free we allocate a large tlsf, free it
    // and try to allocate another tlsf that is near the memory buffer size.
    auto tlsf = manager.createSafeLocalTLSF(40_MB);
    manager.free(tlsf);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newTLSF   = manager.createSafeLocalTLSF(45_MB);
    const auto ptr = newTLSF.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldByMTTLSF)
{
    // For verifying free we allocate a large tlsf, free it
    // and try to allocate another tlsf that is near the memory buffer size.
    auto tlsf = manager.createMTTLSF(40_MB);
    manager.free(tlsf);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newTLSF   = manager.createMTTLSF(45_MB);
    const auto ptr = newTLSF.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, Free_FreesMemoryHeldBySafeMTTLSF)
{
    // For verifying free we allocate a large tlsf, free it
    // and try to allocate another tlsf that is near the memory buffer size.
    auto tlsf = manager.createSafeMTTLSF(40_MB);
    manager.free(tlsf);
    // Ensure that the allocation is successful. Set the value is returned by copy
    // we can try mallocing a small chunk and it shouldn't be a nulltpr.
    auto newTLSF   = manager.createSafeMTTLSF(45_MB);
    const auto ptr = newTLSF.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByLocalTLSF)
{
    auto tlsf         = manager.createLocalTLSF(40_MB);
    const auto result = manager.resize(tlsf, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_LocalTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createLocalTLSF(40_MB);
    manager.resize(tlsf, 20_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(20_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByLocalTLSF)
{
    auto tlsf         = manager.createLocalTLSF(40_MB);
    const auto result = manager.resize(tlsf, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_LocalTLSF_DoesNotUpdateTelemetry)
{
    auto tlsf = manager.createLocalTLSF(40_MB);
    static_cast<void>(tlsf.malloc(1_KB));
    static_cast<void>(tlsf.malloc(1_KB, 128));
    static_cast<void>(tlsf.malloc(1_KB));
    const auto oldTelemetry = tlsf.getTelemetry();

    manager.resize(tlsf, 40_MB);
    const auto telemetry = tlsf.getTelemetry();

    EXPECT_EQ(oldTelemetry.getActiveAllocations(), telemetry.getActiveAllocations());
    EXPECT_EQ(oldTelemetry.getCurrentBufferUsage(), telemetry.getCurrentBufferUsage());
    EXPECT_EQ(oldTelemetry.getCurrentMetadataUsage(), telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(oldTelemetry.getLifetimeAllocations(), telemetry.getLifetimeAllocations());
    EXPECT_EQ(oldTelemetry.getSize(), telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByLocalTLSF)
{
    auto tlsf         = manager.createLocalTLSF(40_MB);
    const auto result = manager.resize(tlsf, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_LocalTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createLocalTLSF(40_MB);
    manager.resize(tlsf, 50_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(50_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeLocalTLSF)
{
    auto tlsf         = manager.createSafeLocalTLSF(40_MB);
    const auto result = manager.resize(tlsf, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeLocalTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createSafeLocalTLSF(40_MB);
    manager.resize(tlsf, 20_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(20_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeLocalTLSF)
{
    auto tlsf         = manager.createSafeLocalTLSF(40_MB);
    const auto result = manager.resize(tlsf, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeLocalTLSF_DoesNotUpdateTelemetry)
{
    auto tlsf = manager.createSafeLocalTLSF(40_MB);
    static_cast<void>(tlsf.malloc(1_KB));
    static_cast<void>(tlsf.malloc(1_KB, 128));
    static_cast<void>(tlsf.malloc(1_KB));
    const auto oldTelemetry = tlsf.getTelemetry();

    manager.resize(tlsf, 40_MB);
    const auto telemetry = tlsf.getTelemetry();

    EXPECT_EQ(oldTelemetry.getActiveAllocations(), telemetry.getActiveAllocations());
    EXPECT_EQ(oldTelemetry.getCurrentBufferUsage(), telemetry.getCurrentBufferUsage());
    EXPECT_EQ(oldTelemetry.getCurrentMetadataUsage(), telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(oldTelemetry.getLifetimeAllocations(), telemetry.getLifetimeAllocations());
    EXPECT_EQ(oldTelemetry.getSize(), telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeLocalTLSF)
{
    auto tlsf         = manager.createSafeLocalTLSF(40_MB);
    const auto result = manager.resize(tlsf, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeLocalTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createSafeLocalTLSF(40_MB);
    manager.resize(tlsf, 50_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(50_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldByMTTLSF)
{
    auto tlsf         = manager.createMTTLSF(40_MB);
    const auto result = manager.resize(tlsf, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_MTTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createMTTLSF(40_MB);
    manager.resize(tlsf, 20_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(20_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldByMTTLSF)
{
    auto tlsf         = manager.createMTTLSF(40_MB);
    const auto result = manager.resize(tlsf, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_MTTLSF_DoesNotUpdateTelemetry)
{
    auto tlsf = manager.createMTTLSF(40_MB);
    static_cast<void>(tlsf.malloc(1_KB));
    static_cast<void>(tlsf.malloc(1_KB, 128));
    static_cast<void>(tlsf.malloc(1_KB));
    const auto oldTelemetry = tlsf.getTelemetry();

    manager.resize(tlsf, 40_MB);
    const auto telemetry = tlsf.getTelemetry();

    EXPECT_EQ(oldTelemetry.getActiveAllocations(), telemetry.getActiveAllocations());
    EXPECT_EQ(oldTelemetry.getCurrentBufferUsage(), telemetry.getCurrentBufferUsage());
    EXPECT_EQ(oldTelemetry.getCurrentMetadataUsage(), telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(oldTelemetry.getLifetimeAllocations(), telemetry.getLifetimeAllocations());
    EXPECT_EQ(oldTelemetry.getSize(), telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldByMTTLSF)
{
    auto tlsf         = manager.createMTTLSF(40_MB);
    const auto result = manager.resize(tlsf, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_MTTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createMTTLSF(40_MB);
    manager.resize(tlsf, 50_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(50_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_ResizesMemoryHeldBySafeMTTLSF)
{
    auto tlsf         = manager.createSafeMTTLSF(40_MB);
    const auto result = manager.resize(tlsf, 20_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(5_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSmallerSize_SafeMTTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createSafeMTTLSF(40_MB);
    manager.resize(tlsf, 20_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(20_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_ResizesMemoryHeldBySafeMTTLSF)
{
    auto tlsf         = manager.createSafeMTTLSF(40_MB);
    const auto result = manager.resize(tlsf, 40_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(10_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToSameSize_SafeMTTLSF_DoesNotUpdateTelemetry)
{
    auto tlsf = manager.createSafeMTTLSF(40_MB);
    static_cast<void>(tlsf.malloc(1_KB));
    static_cast<void>(tlsf.malloc(1_KB, 128));
    static_cast<void>(tlsf.malloc(1_KB));
    const auto oldTelemetry = tlsf.getTelemetry();

    manager.resize(tlsf, 40_MB);
    const auto telemetry = tlsf.getTelemetry();

    EXPECT_EQ(oldTelemetry.getActiveAllocations(), telemetry.getActiveAllocations());
    EXPECT_EQ(oldTelemetry.getCurrentBufferUsage(), telemetry.getCurrentBufferUsage());
    EXPECT_EQ(oldTelemetry.getCurrentMetadataUsage(), telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(oldTelemetry.getLifetimeAllocations(), telemetry.getLifetimeAllocations());
    EXPECT_EQ(oldTelemetry.getSize(), telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_ResizesMemoryHeldBySafeMTTLSF)
{
    auto tlsf         = manager.createSafeMTTLSF(40_MB);
    const auto result = manager.resize(tlsf, 50_MB);
    EXPECT_TRUE(result);
    // Ensure that the allocation is successful.
    const auto ptr = tlsf.malloc(45_MB);
    EXPECT_NE(nullptr, ptr);
}


TEST_F(InternalMemoryManagerTests, ResizeToLargerSize_SafeMTTLSF_UpdatesTelemetry)
{
    auto tlsf = manager.createSafeMTTLSF(40_MB);
    manager.resize(tlsf, 50_MB);
    const auto telemetry = tlsf.getTelemetry();
    EXPECT_EQ(0, telemetry.getActiveAllocations());
    EXPECT_EQ(0, telemetry.getCurrentBufferUsage());
    EXPECT_EQ(0, telemetry.getCurrentMetadataUsage());
    EXPECT_EQ(0, telemetry.getLifetimeAllocations());
    EXPECT_EQ(50_MB, telemetry.getSize());
}


TEST_F(InternalMemoryManagerTests, GetTelemetry_ReturnsATelemetryInstance)
{
    static_cast<void>(manager.createLocalArena(20_MB));
    const auto& tel = manager.getTelemetry();
    EXPECT_EQ(1, tel.getActiveAllocations());
    EXPECT_EQ(20_MB, tel.getCurrentPayloadUsage());
}
