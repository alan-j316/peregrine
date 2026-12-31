#pragma once
/**
 * @file Pool.h
 * @author Alan Abraham P Kochumon
 * @date Created on: July 27, 2026
 *
 * @brief Pool allocator for managing buffers of similar size.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "Policy.h"
#include "peregrine/memory/telemetry/PoolTelemetry.h"

#include <cstdint>
#include <peregrine/core/Multithreading.h>
#include <peregrine/core/Preprocessors.h>


namespace pgn
{

    /**
     * @brief Free list node for pool allocator.
     */
    struct PoolFreeNode
    { PoolFreeNode* next; };


    /**
     * @ingroup Peregrine_Allocators
     * @brief Pool/Chunk memory allocator.
     *
     * @tparam MemoryPolicy         Memory management type. See @ref pgn::MemPolicy.
     * @tparam TelemetryPolicy      Policy indicating whether telemetry is enabled for this allocator.
     *                              See @ref pgn::TelPolicy. Disabled by default.
     * @tparam SafeMode             Policy dictating the safety of this allocator. When in safe mode, certain actions
     *                              like `nullptr` resize or free are handled gracefully, in *Release Mode*. Assertions
     *                              acts as safety value in both mode, given *Debug Mode* is enabled. Disabled by
     *                              default to prevent any performance stalls incurred by conditional checks.
     * @tparam MultithreadingPolicy Policy hinting whether the instance can handle multithreading safety.
     *                              Default: @ref mt::MTPolicy::NoMTPolicy.
     */
    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled,
              SafeModePolicy SafeMode = SafeModePolicy::Unsafe, mt::MTPolicy MultithreadingPolicy = mt::MTPolicy::NoMT>
    class Pool
    {
    public:
        /**
         * @brief Create a pool allocator with internal managed buffer.
         *
         * @param[in] poolSize       The total capacity of the pool allocator in bytes.
         * @param[in] chuckSize      The per fragment/chunk size of the pool in bytes.
         * @param[in] chunkAlignment The base alignment for each fragment/chunk.
         *
         * @remarks API specialized for @ref pgn::ManagedMemory.
         *
         * @warning This allocator is NOT thread-safe by default.
         */
        [[nodiscard]] explicit constexpr Pool(size_t poolSize, size_t chuckSize, size_t chunkAlignment) noexcept
            requires(MemoryPolicy == MemPolicy::Internal);


        /**
         * @brief Create a pool allocator with unmanaged memory.
         *
         * @param[in,out] pBuffer    The memory buffer to be used by the allocator.
         * @param[in] bufferSize     The size of the backing buffer in bytes, which will directly
         *                           translate into the pool size.
         * @param[in] chuckSize      The per fragment/chunk size of the pool in bytes.
         * @param[in] chunkAlignment The base alignment for each fragment/chunk.
         *
         * @remarks API specialized for @ref pgn::UnmanagedMemory.
         *
         * @warning This allocator is NOT thread-safe by default.
         */
        [[nodiscard]] explicit constexpr Pool(void* pBuffer, size_t bufferSize, size_t chuckSize,
                                              size_t chunkAlignment) noexcept
            requires(MemoryPolicy == MemPolicy::External);


        /**
         * @brief Copying is strictly prohibited to prevent double-free crashes.
         * @note Use std::move() to transfer ownership of the pool.
         */
        constexpr Pool(const Pool&) = delete;


        /**
         * @brief Copying is strictly prohibited to prevent double-free crashes.
         * @note Use std::move() to transfer ownership of the pool.
         */
        constexpr Pool& operator=(const Pool&) = delete;


        /**
         * @brief Transfer the current Pool's memory to a new object.
         *
         * @param[in,out] pool The pool to move into the new object.
         */
        constexpr Pool(Pool&& pool) noexcept;


        /**
         * @brief Transfer the current Pool's memory to another object.
         *
         * @warning This will delete any buffers held by the LHS object.
         *
         * @param[in,out] pool The pool to move into the object.
         *
         * @return The current pool instance.
         */
        constexpr Pool& operator=(Pool&& pool) noexcept;


        /**
         * @brief Get the maximum possible allocations in the pool.
         */
        [[nodiscard]] constexpr size_t getMaxAllocationCount() const noexcept;


        /**
         * @brief Allocate a chunk from the pool.
         *
         * @warning Does not check for free space availability in *Release Mode*.
         * @warning The memory block may NOT be zero-initialized.
         *
         * @return A `void pointer` to starting memory address of the allocation.
         *
         * @relatedalso alloc
         */
        [[nodiscard]] void* malloc() noexcept;


        /**
         * @brief Allocate an object of type @p T in the pool and initialize it with @p args.
         *
         * @note sizeof(T) must be less than or equal to chunk size, and checks are made in *Debug Mode* ONLY.
         *
         * @tparam T    The type of object to allocate.
         * @tparam Args The type of arguments to instantiate the object.
         *
         * @param[in] args      The arguments to instantiate the object.
         *
         * @return A reference to the allocated memory.
         *
         * @relatedalso malloc
         */
        template <typename T, typename... Args>
        [[nodiscard]] T* alloc(Args... args) noexcept;


        /**
         * @brief Free memory the @p ptr from pool.
         *
         * @note If you are freeing data allocated using @ref alloc, use @ref alloc as it will call the class destructor
         *       for non-trivial types.
         *
         * @warning Does not check for invalid states including out-of-bounds and `nullptr` free in *Release Mode*.
         *
         * @param[in] ptr The pointer to free upto.
         *
         * @return A boolean status indicating whether the free was valid.
         *         **Validation is available ONLY for SafePool in Release Mode**
         *
         * @relatedalso free
         * @relatedalso clear
         */
        bool mfree(void* ptr) noexcept;


        /**
         * @brief Safely free memory allocated with @ref alloc<T>.
         *
         * @note Destructor is called for non-trivially destructible types.
         *
         * @tparam T  The data type of the memory pointer.
         *
         * @param[in] ptr The object pointer to free.
         *
         * @return A boolean status indicating whether the free was valid.
         *         **Validation is available ONLY for SafePool in Release Mode**
         *
         * @relatedalso mfree
         * @relatedalso clear
         */
        template <typename T>
        bool free(T* ptr) noexcept;


        /**
         * @brief Free the entire pool, resetting to a fresh state.
         * @warning Clearing in multithreaded environments is Undefined Behavior.
         *
         * @relatedalso  free
         * @relatedalso  mfree
         */
        void clear();


        /**
         * @brief Stack Destructor. Frees the internal buffer.
         *
         * @note For clearing the Stack, use @ref clear, or to move free individual frames use @ref free.
         *
         * @remarks API specialized for @ref pgn::ManagedMemory.
         */
        ~Pool() noexcept
            requires(MemoryPolicy == MemPolicy::Internal);


        /**
         * @brief Stack Destructor.
         *
         * @note For clearing the Stack, use @ref clear, or to move free individual frames use @ref free.
         *
         * @warning Will not free the backing buffer since it is managed by the user.
         *
         * @remarks API specialized for @ref pgn::UnmanagedMemory.
         */
        ~Pool() noexcept
            requires(MemoryPolicy == MemPolicy::External)
        = default;


        /**
         * @brief Get the telemetry instance.
         *
         * @return A telemetry instance if telemetry policy is not Disabled, else an empty struct.
         */
        [[nodiscard]] PGN_INLINE constexpr const PoolTelemetryType<TelemetryPolicy>& getTelemetry() const noexcept
        { return _telemetry; };


        /**
         * @brief Return whether telemetry is enabled for this pool.
         */
        [[nodiscard]] static constexpr bool isTelemetryEnabled() noexcept;




    private:
        uint8_t* _buffer;
        size_t _size, _chunkSize, _chunkAlignment, _initialAlignmentPadding, _chunkCount;
        PoolFreeNode* _head;
        PGN_NO_UNIQUE_ADDR PoolTelemetryType<TelemetryPolicy> _telemetry{ 0 };
        PGN_NO_UNIQUE_ADDR mt::MutexType<MultithreadingPolicy> _mutex;

        // For freeing the allocators from memory manager
        template <TelPolicy, MemPolicy>
        friend class MemoryManager; // NOLINT


        /**
         * @brief Internal helper for allocating memory chunk from the pool.
         * @return A pointer to the allocated chunk.
         */
        [[nodiscard]] void* _mallocInternal() noexcept;


        /**
         * @brief Internal helper for freeing memory from the pool.
         * @param ptr The base address pointer to the chunk to free.
         * @return True if the allocation was freed.
         * @return False otherwise.
         */
        bool _mfreeInternal(void* ptr) noexcept;


#ifdef ENABLE_PEREGRINE_TESTS
    // FRIEND TEST macros for verifying internal states
    #include <gtest/gtest_prod.h>




        FRIEND_TEST(ManagedPoolAllocatorTests, Ctor_InitializesMemberVariables);
        FRIEND_TEST(ManagedPoolAllocatorTests, Ctor_ClearsThePool);
        FRIEND_TEST(ManagedPoolAllocatorTests, Clear_FillsTheMemoryWithChunkCountPoolFreeNodes);
        FRIEND_TEST(ManagedPoolAllocatorTests, GetMaxAllocationCount_ReturnsChunkCount);
        FRIEND_TEST(ManagedPoolAllocatorTests, Ctor_InitializesTelemetryWithCorrectValues);
        FRIEND_TEST(ManagedPoolAllocatorTests, MoveCtor_ClearsMovedPool);
        FRIEND_TEST(ManagedPoolAllocatorTests, MoveCtor_ClearsMovedPool);
        FRIEND_TEST(ManagedPoolAllocatorTests, MoveCtor_MovesBufferIntoNewObject);
        FRIEND_TEST(ManagedPoolAllocatorTests, MoveAssign_ClearsMovedPool);
        FRIEND_TEST(ManagedPoolAllocatorTests, MoveAssign_MovesBufferIntoNewObject);
        FRIEND_TEST(ManagedPoolAllocatorTests, MoveAssign_SelfAssignmentReturnsTheSamePool);
        FRIEND_TEST(ManagedPoolAllocatorTests, MoveAssign_DeletingOriginalPoolDoNotDeleteTheNewPoolsMemory);

        FRIEND_TEST(PoolAllocatorAlignmentTests, Managed_Ctor_AlignsBaseAddress);
        FRIEND_TEST(PoolAllocatorAlignmentTests, Managed_Ctor_AlignsChunksize);


        FRIEND_TEST(UnmanagedPoolAllocatorTests, Ctor_InitializesMemberVariables);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, Ctor_ClearsThePool);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, Clear_FillsTheMemoryWithChunkCountPoolFreeNodes);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, GetMaxAllocationCount_ReturnsChunkCount);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, Ctor_InitializesTelemetryWithCorrectValues);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, MoveCtor_ClearsMovedPool);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, MoveCtor_ClearsMovedPool);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, MoveCtor_MovesBufferIntoNewObject);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, MoveAssign_ClearsMovedPool);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, MoveAssign_MovesBufferIntoNewObject);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, MoveAssign_SelfAssignmentReturnsTheSamePool);
        FRIEND_TEST(UnmanagedPoolAllocatorTests, MoveAssign_DeletingOriginalPoolDoNotDeleteTheNewPoolsMemory);

        FRIEND_TEST(PoolAllocatorAlignmentTests, Unmanaged_Ctor_AlignsBaseAddress);
        FRIEND_TEST(PoolAllocatorAlignmentTests, Unmanaged_Ctor_AlignsChunksize);

#endif
    };

}; // namespace pgn



#include "Pool.tpp"
