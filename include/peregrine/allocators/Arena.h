#pragma once
/**
 * @file Arena.h
 * @author Alan Abraham P Kochumon
 * @date Created on: May 02, 2026
 *
 * @brief Arena/Linear Memory Allocator.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "Policy.h"
#include "peregrine/telemetry/ArenaTelemetry.h"
#include "peregrine/utils/Multithreading.h"
#include "peregrine/utils/Preprocessors.h"

#include <cstdint>
#include <span>


namespace pmm
{
    /// Forward Declaration
    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    struct TempArena; // NOLINT


    /**
     * @ingroup Peregrine_Allocators
     * @brief Linear memory allocator.
     *
     * @tparam MemoryPolicy         Memory management type. See @ref pmm::MemPolicy.
     * @tparam TelemetryPolicy      Policy indicating whether telemetry is enabled for this allocator.
     *                              See @ref pmm::TelPolicy. Disabled by default.
     * @tparam SafeMode             Policy dictating the safety of this allocator. When in safe mode, certain actions
     *                              like `nullptr` resize or free are handled gracefully, in *Release Mode*. Assertions
     *                              acts as safety value in both mode, given *Debug Mode* is enabled. Disabled by
     *                              default to prevent any performance stalls incurred by conditional checks.
     * @tparam MultithreadingPolicy Policy hinting whether the instance can handle multithreading safety.
     *                              Default: @ref mt::MTPolicy::NoMTPolicy.
     */
    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled,
              SafeModePolicy SafeMode = SafeModePolicy::Unsafe, mt::MTPolicy MultithreadingPolicy = mt::MTPolicy::NoMT>
    struct Arena
    {
        /**
         * @brief Allocate a new physical memory vault from the Operating System.
         *
         * @note When telemetry is enabled, allocates a Telemetry instance on the **Heap**.
         * @note The memory block is zero-initialized.
         *
         * @param[in] arenaSize The total capacity of the arena in bytes.
         *
         * @warning This allocator is Linear and is NOT thread-safe by default.
         *
         * @remarks API specialized for @ref pmm::ManagedMemory.
         */
        constexpr explicit Arena(size_t arenaSize) noexcept
            requires(MemoryPolicy == MemPolicy::Internal);


        /**
         * @brief Allocate a new physical memory vault from the Operating System.
         *
         * @note When telemetry is enabled, allocates a Telemetry instance on the **Heap**.
         *
         * @param[in,out] pBuffer The memory buffer to be used by the allocator.
         * @param[in] bufferSize  The size of the backing buffer in bytes, which will directly
         *                        translate into the arena size.
         *
         * @warning This allocator is Linear and is NOT thread-safe by default.
         *
         * @remarks API specialized for @ref pmm::UnmanagedMemory.
         */
        constexpr explicit Arena(void* pBuffer, size_t bufferSize) noexcept
            requires(MemoryPolicy == MemPolicy::External);


        /**
         * @brief Destroy Arena, freeing up any memory it holds.
         *
         * @note For clearing the Arena, use @ref clear.
         *
         * @remarks API specialized for @ref pmm::ManagedMemory.
         */
        constexpr ~Arena() noexcept
            requires(MemoryPolicy == MemPolicy::Internal);


        /**
         * @brief Arena Destructor.
         * @note User must free the buffer they provided.
         *
         * @remarks API specialized for @ref pmm::UnmanagedMemory.
         */
        constexpr ~Arena() noexcept
            requires(MemoryPolicy == MemPolicy::External)
        = default;


        /**
         * @brief Copying is strictly prohibited to prevent double-free crashes.
         * @note Use std::move() to transfer ownership of the arena.
         */
        constexpr Arena(const Arena&) = delete;


        /**
         * @brief Copying is strictly prohibited to prevent double-free crashes.
         * @note Use std::move() to transfer ownership of the arena.
         */
        constexpr Arena& operator=(const Arena&) = delete;


        /**
         * @brief Transfer the current Arena's memory to a new object.
         *
         * @param[in,out] arena The arena to move into the new object.
         */
        constexpr Arena(Arena&& arena) noexcept;


        /**
         * @brief Transfer the current Arena's memory to another object.
         *
         * @warning This will delete any buffers held by the LHS object.
         *
         * @param[in,out] arena The arena to move into the object.
         *
         * @return The current arena instance.
         */
        constexpr Arena& operator=(Arena&& arena) noexcept;


        /**
         * @brief Get the free capacity in bytes of the arena.
         * @return The free capacity of the arena in bytes.
         */
        [[nodiscard]] constexpr size_t freeSize() const noexcept;


        /**
         * @brief Get the used capacity in bytes of the arena.
         * @return The used capacity of the arena in bytes.
         */
        [[nodiscard]] constexpr size_t usedSize() const noexcept;


        /**
         * @brief Get the total capacity in bytes of the arena.
         * @return The total capacity of the arena.
         */
        [[nodiscard]] constexpr size_t size() const noexcept;


        /**
         * @brief Allocate @p bytes of memory.
         *
         * @param size      The memory in bytes to allocate from the Arena.
         * @param alignment The alignment to use when allocating memory (in bytes).
         *                  Defaults to sizeof(void*) which is 8 bytes in 64-bit machines.
         *
         * @warning Can cause internal fragmentation, when aligning ill-aligned values.
         * @warning Does not check for free space availability in *Release Mode*. // TODO
         * @warning The memory block may NOT be zero-initialized.
         *
         * @return A void pointer to the start of allocated memory or
         *         `nullptr` if the arena cannot allocate memory of requested size.
         */
        [[nodiscard]] void* malloc(size_t size, size_t alignment = sizeof(void*)) noexcept;

        
        /**
         * @brief Allocate a block of memory.
         * @note Guarantees zeroed-out buffer.
         * @note Alignment cannot be requested for allocations made with this method.
         *
         * @param count Number of objects.
         * @param size  Size of each object.
         * @return A pointer to the beginning of allocated memory.
         */
        [[nodiscard]] void* calloc(size_t count, size_t size) noexcept;


        /**
         * @brief Allocate an object of type @p T in the arena with natural alignment.
         *
         * @note Memory gets aligned to the default of alignment of @p T.
         *
         * @tparam T    The type of object to allocate.
         * @tparam Args The type of arguments to instantiate the object.
         *
         * @param args The arguments to instantiate the object.
         *
         * @return A reference to the allocated memory.
         */
        template <typename T, typename... Args>
        [[nodiscard]] T* alloc(Args... args) noexcept;


        /**
         * @brief Allocate a contiguous memory block for an array of @p count objects.
         *
         * @note This function allocates raw, uninitialized memory aligned to type @p T.
         *       Object constructors are NOT called automatically. You must manually construct
         *       the objects in the returned memory (e.g., using placement-new or `std::uninitialized_fill`).
         *
         * @tparam T The type of object to allocate.
         *
         * @param count The total number of contiguous elements requested.
         *
         * @return A `std::span<T>` viewing the allocated memory block.
         *         Returns an empty span (`.empty() == true`) if the Arena lacks sufficient capacity.
         */
        template <typename T>
        [[nodiscard]] std::span<T> allocV(size_t count) noexcept;


        /**
         * @brief Resize @p oldMemory block from @p oldSize to @p newSize.
         *
         * @note This does not resize the arena.
         *
         * @param pOldMemory The pointer to the memory to resize.
         * @param oldSize   The current size of the @p oldMemory.
         * @param newSize   The size to resize @p oldMemory to.
         * @param alignment The byte alignment of the @p oldMemory.
         *                  Default: 8 bytes on a 64-bit machine.
         *
         * @return A reference to the new memory location in arena or nullptr if allocation fails.
         *
         * @relatedalso resizeFast
         * @relatedalso resizeLast
         */
        [[nodiscard]] void* resize(void* pOldMemory, size_t oldSize, size_t newSize,
                                   size_t alignment = sizeof(void*)) noexcept;


        /**
         * @brief Resize @p oldMemory block from @p oldSize to @p newSize.
         *
         * @note Arena will not be resized.
         * @note Passing `0` as @p newSize will not deallocate memory, and is undefined behavior in release mode.
         * @note Doesn't optimize memory footprint, as allocation always reserves new memory.
         *       If you want optimal memory usage use @ref resize, or for resizing lastest allocations
         *       without overheads use @ref resizeLast
         *
         * @warning In **Release Mode** safety checks for `nullptr`, and 0 sizes are disabled.
         * @warning Never use this for the latest allocations, as this method bypasses all checks and
         *          allocate a new buffer.
         *
         * @param[in] pOldMemory The pointer to the memory to resize.
         * @param[in] oldSize    The current size of @p pOldMemory.
         * @param[in] newSize    The size to resize @p pOldMemory to.
         * @param[in] alignment  The required alignment.
         *                       Default: 8-bytes on 64-bit machine.
         *
         * @return A reference to the new memory location in arena.
         *
         * @relatedalso resize
         * @relatedalso resizeLast
         */
        [[nodiscard]] void* resizeFast(const void* pOldMemory, size_t oldSize, size_t newSize,
                                       size_t alignment = sizeof(void*));


        /**
         * @brief [NO-OP] Objects cannot be individually freed in an arena.
         *
         * @warning Any non-trivial types must be manually destroyed before clearing the arena.
         *
         * @tparam T  The type of allocated object.
         *
         * @param ptr The pointer to the allocated object.
         */
        template <typename T>
        void free(T* ptr) = delete;


        /**
         * @brief [NO-OP] Byte memory cannot be individually freed in an arena.
         *
         * @param ptr  Address of the allocation.
         * @param size Size of allocation.
         */
        void mfree(void* ptr, size_t size) = delete;


        /**
         * @brief Reset the Arena allocator.
         *
         * @note This is not a hard reset.
         *       All memory states may not get erased.
         */
        void clear() noexcept;


        /**
         * @brief Zero out the allocator's buffer.
         *
         * @warning This will completely overwrite the arena entire buffer with zeroes. Only call this method if you
         *          want a zero-ed out arena after clearing.
         * @warning Zeroing out in multithreaded environments is Undefined Behavior.
         */
        void zeroOut() const noexcept;


        /**
         * @brief Get the telemetry instance associated with this arena.
         * @return A const reference to the @ref ArenaTelemetry instance.
         */
        [[nodiscard]] PMM_INLINE constexpr const ArenaTelemetryType<TelemetryPolicy>& getTelemetry() const noexcept
        { return _telemetry; };


    private:
        uint8_t* _buffer;
        uint64_t _arenaSize, _offset, _prevOffset;
        PMM_NO_UNIQUE_ADDR ArenaTelemetryType<TelemetryPolicy> _telemetry{ 0 };
        PMM_NO_UNIQUE_ADDR mt::MutexType<MultithreadingPolicy> _mutex;

        /**
         * @brief Align the internal buffer to @p alignment.
         * @param alignment The memory alignment to align the buffer to.
         */
        void _alignForward(size_t alignment) noexcept;


        /**
         * @brief Internal helper for allocation.
         * @note This is not a thread-safe method.
         * @param size      The allocation size in bytes.
         * @param alignment The alignment of allocation, must be a power of 2.
         * @return A pointer to the starting memory address.
         * @return A nullptr if there is space available if Safe Mode is on and build is in *Release Mode*.
         */
        [[nodiscard]] void* _mallocInternal(size_t size, size_t alignment) noexcept;


        [[nodiscard]] void* _resizeInternal(void* pOldMemory, size_t oldSize, size_t newSize,
                                            size_t alignment = sizeof(void*)) noexcept;


        // For internal variable access
        friend struct TempArena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>;
        // For freeing the allocators from memory manager
        template <TelPolicy, MemPolicy>
        friend class MemoryManager; // NOLINT

#ifdef ENABLE_PMM_TESTS
    // FRIEND TEST macros for verifying internal states
    #include <gtest/gtest_prod.h>




        FRIEND_TEST(ManagedArenaTests, MoveCtor_ClearsMovedArena);
        FRIEND_TEST(ManagedArenaTests, MoveCtor_MovesBufferIntoNewObject);
        FRIEND_TEST(ManagedArenaTests, MoveAssign_ClearsMovedArena);
        FRIEND_TEST(ManagedArenaTests, MoveAssign_MovesBufferIntoNewObject);
        FRIEND_TEST(ManagedArenaTests, MoveAssign_SelfAssignmentReturnsTheSameArena);
        FRIEND_TEST(ManagedArenaTests, MoveAssign_DeletingOriginalArenaDoNotDeleteTheNewArenasMemory);
        FRIEND_TEST(ManagedArenaTests, Malloc_MovesPrevOffset);
        FRIEND_TEST(ManagedArenaTests, Alloc_MovesPrevOffset);
        FRIEND_TEST(ManagedArenaTests, Malloc_UpdatesTelemetryPadding);
        FRIEND_TEST(ManagedArenaTests, Alloc_UpdatesTelemetryPadding);
        FRIEND_TEST(ManagedArenaTests, AllocV_UpdatesTelemetryPadding);
        FRIEND_TEST(ManagedArenaTests, Resize_LatestAllocationResizeBuffer);
        FRIEND_TEST(ManagedArenaTests, Resize_LatestAllocationOnlyResizeByOffsetDifference);
        FRIEND_TEST(ManagedArenaTests, Clear_ResetsOffsetToZero);
        FRIEND_TEST(ManagedArenaTests, ZeroOut_ZeroesOutTheInternalBuffer);

        FRIEND_TEST(UnmanagedArenaTests, MoveCtor_ClearsMovedArena);
        FRIEND_TEST(UnmanagedArenaTests, MoveCtor_MovesBufferIntoNewObject);
        FRIEND_TEST(UnmanagedArenaTests, MoveAssign_ClearsMovedArena);
        FRIEND_TEST(UnmanagedArenaTests, MoveAssign_MovesBufferIntoNewObject);
        FRIEND_TEST(UnmanagedArenaTests, MoveAssign_SelfAssignmentReturnsTheSameArena);
        FRIEND_TEST(UnmanagedArenaTests, MoveAssign_DeletingOriginalArenaDoNotDeleteTheNewArenasMemory);
        FRIEND_TEST(UnmanagedArenaTests, Malloc_MovesPrevOffset);
        FRIEND_TEST(UnmanagedArenaTests, Alloc_MovesPrevOffset);
        FRIEND_TEST(UnmanagedArenaTests, Malloc_UpdatesTelemetryPadding);
        FRIEND_TEST(UnmanagedArenaTests, Alloc_UpdatesTelemetryPadding);
        FRIEND_TEST(UnmanagedArenaTests, AllocV_UpdatesTelemetryPadding);
        FRIEND_TEST(UnmanagedArenaTests, Resize_LatestAllocationResizeBuffer);
        FRIEND_TEST(UnmanagedArenaTests, Resize_LatestAllocationOnlyResizeByOffsetDifference);
        FRIEND_TEST(UnmanagedArenaTests, Clear_ResetsOffsetToZero);
#endif
    };

    ///< Ensure that Arena is a monotonic allocator.
    static_assert(MonotonicAllocator<Arena<>>);

} // namespace pmm


#include "Arena.tpp"
