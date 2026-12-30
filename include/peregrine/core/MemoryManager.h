#pragma once
/**
 * @file MemoryManager.h
 * @author Alan Abraham P Kochumon
 * @date Created on: October 29, 2026
 *
 * @brief Centralized memory manager with multithreading support.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include "peregrine/allocators/Arena.h"
#include "peregrine/allocators/Pool.h"
#include "peregrine/allocators/Stack.h"
#include "peregrine/allocators/TLSF.h"
#include "peregrine/core/Alias.h"

#include <bitset>
#include <cstdint>


// TODO: #define PMM_ENFORCE_NO_OUT_OF_BOUNDS_FREE: Perform checks to ensure that the memory is not freed out-of-bounds

namespace pmm
{
    /// @ingroup Peregrine_Core
    ///
    /// @brief Multithreadable memory manager.
    /// @tparam TelemetryPolicy Telemetry policy used by the memory manager. Enabled by default.
    ///                         Enabling Telemetry has more memory overhead for storing telemetry as well as a slight
    ///                         performance overhead.
    /// @tparam MemoryPolicy    Dictates whether the buffer is supplied externally or owned internally.
    ///                         Internally managed by default.
    template <TelPolicy TelemetryPolicy = TelPolicy::Enabled, MemPolicy MemoryPolicy = MemPolicy::Internal>
    class MemoryManager
    {
    public:
        /**
         * @brief Initialize a memory manager with the given @p size.
         * @param[in] size Size in bytes.
         *
         * @note API special for MemPolicy::Internal.
         * @note The buffer will be owned and managed internally.
         */
        explicit constexpr MemoryManager(size_t size) noexcept
            requires(MemoryPolicy == MemPolicy::Internal);


        /**
         * @brief Initialize a memory manager with the given @p size and buffer.
         * @param[in] pBuffer A pointer to the buffer to use.
         * @param[in] size    Size in bytes.
         *
         * @note API special for MemPolicy::External.
         * @note The pBuffer should account for the internal context's size, which can be queried with
         *       @ref MemoryManager<...>::getContextSize() if `PMM_ALLOC_MEM_MGR_ON_STACK` is not defined.
         */
        constexpr MemoryManager(void* pBuffer, size_t size) noexcept
            requires(MemoryPolicy == MemPolicy::External);


        /**
         * @brief Create a thread-local arena.
         * @param[in] size The size of the arena. Must be less than the total available size.
         * @return An arena instance.
         */
        [[nodiscard]] constexpr LocalArena<MemPolicy::External, TelemetryPolicy> createLocalArena(size_t size) noexcept;


        /**
         * @brief Create a thread-local arena with safe mode.
         * @param[in] size The size of the arena. Must be less than the total available size.
         * @return An arena instance.
         */
        [[nodiscard]] constexpr SafeLocalArena<MemPolicy::External, TelemetryPolicy> createSafeLocalArena(
            size_t size) noexcept;


        /**
         * @brief Create a multithreading safe arena.
         * @param[in] size The size of the arena. Must be less than the total available size.
         * @return An arena instance.
         */
        [[nodiscard]] constexpr MTArena<MemPolicy::External, TelemetryPolicy> createMTArena(size_t size) noexcept;


        /**
         * @brief Create a multithreading safe arena with safe mode.
         * @param[in] size The size of the arena. Must be less than the total available size.
         * @return An arena instance.
         */
        [[nodiscard]] constexpr SafeMTArena<MemPolicy::External, TelemetryPolicy> createSafeMTArena(
            size_t size) noexcept;


        /**
         * @brief Create a thread-local stack.
         * @param[in] size The size of the stack. Must be less than the total available size.
         * @return A stack instance.
         */
        [[nodiscard]] constexpr LocalStack<MemPolicy::External, TelemetryPolicy> createLocalStack(size_t size) noexcept;


        /**
         * @brief Create a thread-local stack with safe mode.
         * @param[in] size The size of the stack. Must be less than the total available size.
         * @return A stack instance.
         */
        [[nodiscard]] constexpr SafeLocalStack<MemPolicy::External, TelemetryPolicy> createSafeLocalStack(
            size_t size) noexcept;


        /**
         * @brief Create a multithreading safe stack.
         * @param[in] size The size of the stack. Must be less than the total available size.
         * @return A stack instance.
         */
        [[nodiscard]] constexpr MTStack<MemPolicy::External, TelemetryPolicy> createMTStack(size_t size) noexcept;


        /**
         * @brief Create a multithreading safe stack with safe mode.
         * @param[in] size The size of the stack. Must be less than the total available size.
         * @return A stack instance.
         */
        [[nodiscard]] constexpr SafeMTStack<MemPolicy::External, TelemetryPolicy> createSafeMTStack(
            size_t size) noexcept;


        /**
         * @brief Create a thread-local pool.
         * @param[in] capacity       The total number of element every held by the pool.
         * @param[in] chunkSize      Size requirement of the element.
         * @param[in] chunkAlignment Alignment requirement of the element.
         * @return A pool instance.
         */
        [[nodiscard]] constexpr LocalPool<MemPolicy::External, TelemetryPolicy> createLocalPool(
            size_t capacity, size_t chunkSize, size_t chunkAlignment = sizeof(void*)) noexcept;


        /**
         * @brief Create a thread-local pool with safe mode.
         * @param[in] capacity       The total number of element every held by the pool.
         * @param[in] chunkSize      Size requirement of the element.
         * @param[in] chunkAlignment Alignment requirement of the element.
         * @return A pool instance.
         */
        [[nodiscard]] constexpr SafeLocalPool<MemPolicy::External, TelemetryPolicy> createSafeLocalPool(
            size_t capacity, size_t chunkSize, size_t chunkAlignment = sizeof(void*)) noexcept;


        /**
         * @brief Create a multithreading safe pool.
         * @param[in] capacity       The total number of element every held by the pool.
         * @param[in] chunkSize      Size requirement of the element.
         * @param[in] chunkAlignment Alignment requirement of the element.
         * @return A pool instance.
         */
        [[nodiscard]] constexpr MTPool<MemPolicy::External, TelemetryPolicy> createMTPool(
            size_t capacity, size_t chunkSize, size_t chunkAlignment = sizeof(void*)) noexcept;


        /**
         * @brief Create a multithreading safe pool with safe mode.
         * @param[in] capacity       The number of elements in the pool.
         * @param[in] chunkSize      Size requirement of the element.
         * @param[in] chunkAlignment Alignment requirement of the element.
         * @return A pool instance.
         */
        [[nodiscard]] constexpr SafeMTPool<MemPolicy::External, TelemetryPolicy> createSafeMTPool(
            size_t capacity, size_t chunkSize, size_t chunkAlignment = alignof(void*)) noexcept;


        /**
         * @brief Create a thread-local TLSF.
         * @param[in] size The size of the TLSF. Must be less than the total available size.
         * @return A TLSF instance.
         */
        [[nodiscard]] constexpr LocalTLSF<MemPolicy::External, TelemetryPolicy> createLocalTLSF(size_t size) noexcept;


        /**
         * @brief Create a thread-local TLSF with safe mode.
         * @param[in] size The size of the TLSF. Must be less than the total available size.
         * @return A TLSF instance.
         */
        [[nodiscard]] constexpr SafeLocalTLSF<MemPolicy::External, TelemetryPolicy> createSafeLocalTLSF(
            size_t size) noexcept;


        /**
         * @brief Create a multithreading safe TLSF.
         * @param[in] size The size of the TLSF. Must be less than the total available size.
         * @return A TLSF instance.
         */
        [[nodiscard]] constexpr MTTLSF<MemPolicy::External, TelemetryPolicy> createMTTLSF(size_t size) noexcept;


        /**
         * @brief Create a multithreading safe TLSF with safe mode.
         * @param[in] size The size of the TLSF. Must be less than the total available size.
         * @return A TLSF instance.
         */
        [[nodiscard]] constexpr SafeMTTLSF<MemPolicy::External, TelemetryPolicy> createSafeMTTLSF(size_t size) noexcept;


        /**
         * @brief Free an allocator created from this memory manager.
         * @tparam Allocator The type of allocator to free.
         * @param[in] allocator The allocator to free. Must be an allocator allocated from the memory manager.
         */
        template <typename Allocator>
            requires ExternalAllocator<Allocator, TelemetryPolicy>
        constexpr void free(const Allocator& allocator) noexcept;


        /**
         * @brief Resize an allocator created from this memory manager.
         * @details Resize the allocator's capacity. The passed in allocator will be resized to the new size.
         * @note In case of resize failures or if the allocator has the same capacity,
         *       the allocator and telemetry will not be modified.
         * @warning Resizing an allocator will invalidate all the allocations made from it.
         *
         * @tparam Allocator The type of allocator to resize.
         *
         * @param[in,out] allocator The allocator to resize. Must be an allocator allocated from the memory manager.
         * @param[in]     newSize   The new size of the allocator.
         *
         * @return True if the resize was successful.
         * @return False otherwise.
         */
        template <typename Allocator>
            requires(ExternalAllocator<Allocator, TelemetryPolicy> &&
                     !ExternalPoolAllocator<Allocator, TelemetryPolicy>)
        constexpr bool resize(Allocator& allocator, size_t newSize) noexcept;


        /**
         * @brief Resize a pool allocator created from this memory manager.
         * @details Resize the allocator's capacity. The passed in allocator will be resized to the new size.
         * @note In case of resize failures or if the allocator has the same capacity,
         *       the allocator and telemetry will not be modified.
         * @warning Resizing an allocator will invalidate all the allocations made from it.
         *
         * @tparam Allocator The type of allocator to resize.
         *
         * @param[in,out] allocator    The allocator to resize. Must be an allocator allocated from the memory manager.
         * @param[in]     newCapacity  The new capacity(number of allocatable chunks) of the allocator.
         * @param[in]     newChunkSize The new chunk size of the allocator.
         * @param[in]     newAlignment The new chunk alignment of the allocator.
         *
         * @return True if the resize was successful.
         * @return False otherwise.
         */
        template <typename Allocator>
            requires ExternalPoolAllocator<Allocator, TelemetryPolicy>
        constexpr bool resize(Allocator& allocator, size_t newCapacity, size_t newChunkSize,
                              size_t newAlignment = alignof(void*)) noexcept;


        /**
         * @brief Get telemetry data for the memory manager.
         * @return A TLSF telemetry instance that measures the memory footprint of the manager's allocations.
         */
        [[nodiscard]] constexpr const TLSFTelemetryType<TelemetryPolicy>& getTelemetry() const noexcept
        { return _internalAllocator.getTelemetry(); }

    private:
        uint8_t* _buffer{};
        size_t _totalSize;
        mt::SpinLock _lock{}; // TODO: Add MT support and tests
        /// Internal TLSF allocator for managing memory for the other allocators.
        SafeMTTLSF<MemPolicy::External, TelemetryPolicy> _internalAllocator;
        // TODO: Add allocator tags(make tags owned by allocators)
    };
} // namespace pmm


// Size profile
// pmm::MemoryManager manager{};
// static_assert(sizeof(manager) == 217328);

/** @} */

#include "MemoryManager.tpp"
