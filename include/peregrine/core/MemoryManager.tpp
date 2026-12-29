#pragma once
/**
 * @file MemoryManager.tpp
 * @author Alan Abraham P Kochumon
 * @date Created on: October 29, 2026
 *
 * @brief Implementation of member function declared in MemoryManager.h
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include "Alias.h"
#include "peregrine/utils/Preprocessors.h"

namespace pmm
{
    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr MemoryManager<TelemetryPolicy, MemoryPolicy>::MemoryManager(const size_t size) noexcept
        requires(MemoryPolicy == MemPolicy::Internal)
        : _buffer{ static_cast<uint8_t*>(memAlloc(size)) }, _totalSize{ size }, _internalAllocator(_buffer, size)
    {}


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr MemoryManager<TelemetryPolicy, MemoryPolicy>::MemoryManager(void* pBuffer,
                                                                                     const size_t size) noexcept
        requires(MemoryPolicy == MemPolicy::External)
        : _buffer{ static_cast<uint8_t*>(pBuffer) }, _totalSize{ size }, _internalAllocator(pBuffer, size)
    {}


    /// +---------------------------------------------------------------------------------------+
    /// |                                ARENA                                                  |
    /// +---------------------------------------------------------------------------------------+

    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr LocalArena<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createLocalArena(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);
        return LocalArena<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeLocalArena<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeLocalArena(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);
        return SafeLocalArena<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr MTArena<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createMTArena(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);
        return MTArena<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeMTArena<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeMTArena(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);
        return SafeMTArena<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }



    /// +---------------------------------------------------------------------------------------+
    /// |                                STACK                                                  |
    /// +---------------------------------------------------------------------------------------+

    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr LocalStack<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createLocalStack(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return LocalStack<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeLocalStack<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeLocalStack(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return SafeLocalStack<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr MTStack<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createMTStack(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return MTStack<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeMTStack<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeMTStack(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return SafeMTStack<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }

    /// +---------------------------------------------------------------------------------------+
    /// |                                POOL                                                   |
    /// +---------------------------------------------------------------------------------------+

    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr LocalPool<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createLocalPool(const size_t capacity, const size_t chunkSize,
                                                        const size_t chunkAlignment) noexcept
    {
        // [Chunk 0 + Chunk Misalignment][Chunk 1 + Chunk Misalignment]...
        // Hackers Delight [3-2]
        // NOTE: The original equation is (x + 7) & -8, where 8 is the rounding factor.
        //       But MSVC gives warnings about "unary minus applied to unsigned type",
        //       so, we can use ~(chunkAlignment - 1) which gives the same result.
        const auto alignedChunkSize = (chunkSize + (chunkAlignment - 1)) & ~(chunkAlignment - 1);
        const auto totalSize        = alignedChunkSize * capacity;

        const auto buffer = _internalAllocator.malloc(totalSize, chunkAlignment);
        return LocalPool<MemPolicy::External, TelemetryPolicy>(buffer, totalSize, alignedChunkSize, chunkAlignment);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeLocalPool<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeLocalPool(const size_t capacity, const size_t chunkSize,
                                                            const size_t chunkAlignment) noexcept
    {
        // [Chunk 0 + Chunk Misalignment][Chunk 1 + Chunk Misalignment]...
        // Hackers Delight [3-2]
        // NOTE: The original equation is (x + 7) & -8, where 8 is the rounding factor.
        //       But MSVC gives warnings about "unary minus applied to unsigned type",
        //       so, we can use ~(chunkAlignment - 1) which gives the same result.
        const auto alignedChunkSize = (chunkSize + (chunkAlignment - 1)) & ~(chunkAlignment - 1);
        const auto totalSize        = alignedChunkSize * capacity;

        const auto buffer = _internalAllocator.malloc(totalSize, chunkAlignment);
        return SafeLocalPool<MemPolicy::External, TelemetryPolicy>(buffer, totalSize, alignedChunkSize, chunkAlignment);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr MTPool<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createMTPool(const size_t capacity, const size_t chunkSize,
                                                     const size_t chunkAlignment) noexcept
    {
        // [Chunk 0 + Chunk Misalignment][Chunk 1 + Chunk Misalignment]...
        // Hackers Delight [3-2]
        // NOTE: The original equation is (x + 7) & -8, where 8 is the rounding factor.
        //       But MSVC gives warnings about "unary minus applied to unsigned type",
        //       so, we can use ~(chunkAlignment - 1) which gives the same result.
        const auto alignedChunkSize = (chunkSize + (chunkAlignment - 1)) & ~(chunkAlignment - 1);
        const auto totalSize        = alignedChunkSize * capacity;

        const auto buffer = _internalAllocator.malloc(totalSize, chunkAlignment);
        return MTPool<MemPolicy::External, TelemetryPolicy>(buffer, totalSize, alignedChunkSize, chunkAlignment);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeMTPool<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeMTPool(const size_t capacity, const size_t chunkSize,
                                                         const size_t chunkAlignment) noexcept
    {
        // [Chunk 0 + Chunk Misalignment][Chunk 1 + Chunk Misalignment]...
        // Hackers Delight [3-2]
        // NOTE: The original equation is (x + 7) & -8, where 8 is the rounding factor.
        //       But MSVC gives warnings about "unary minus applied to unsigned type",
        //       so, we can use ~(chunkAlignment - 1) which gives the same result.
        const auto alignedChunkSize = (chunkSize + (chunkAlignment - 1)) & ~(chunkAlignment - 1);
        const auto totalSize        = alignedChunkSize * capacity;

        const auto buffer = _internalAllocator.malloc(totalSize, chunkAlignment);
        return SafeMTPool<MemPolicy::External, TelemetryPolicy>(buffer, totalSize, alignedChunkSize, chunkAlignment);
    }



    /// +---------------------------------------------------------------------------------------+
    /// |                                 TLSF                                                  |
    /// +---------------------------------------------------------------------------------------+

    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr LocalTLSF<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createLocalTLSF(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return LocalTLSF<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeLocalTLSF<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeLocalTLSF(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return SafeLocalTLSF<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr MTTLSF<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createMTTLSF(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return MTTLSF<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    PMM_INLINE constexpr SafeMTTLSF<MemPolicy::External, TelemetryPolicy> MemoryManager<
        TelemetryPolicy, MemoryPolicy>::createSafeMTTLSF(const size_t size) noexcept
    {
        const auto buffer = _internalAllocator.malloc(size);

        return SafeMTTLSF<MemPolicy::External, TelemetryPolicy>(buffer, size);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    template <typename Allocator>
        requires PeregrineExternalAllocator<Allocator, TelemetryPolicy>
    PMM_INLINE constexpr void MemoryManager<TelemetryPolicy, MemoryPolicy>::free(const Allocator& allocator) noexcept
    {
        [[maybe_unused]] const auto baseManagerAddress   = reinterpret_cast<uintptr_t>(_buffer);
        [[maybe_unused]] const auto baseAllocatorAddress = reinterpret_cast<uintptr_t>(allocator._buffer);
        PMM_ASSERT_MSG(
            baseAllocatorAddress >= baseManagerAddress &&
                baseAllocatorAddress + allocator._size <= baseManagerAddress + _totalSize,
            "[Memory Manager/Free]: Cannot free an allocator that is not allocated from this Memory Manager");
        if constexpr (!std::is_trivially_destructible_v<Allocator>)
        {
            allocator.~Allocator();
        }

        // Free the memory held by the allocator.
        _internalAllocator.mfree(allocator._buffer);
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    template <typename Allocator>
        requires(PeregrineExternalAllocator<Allocator, TelemetryPolicy> &&
                 !PeregrineExternalPoolAllocator<Allocator, TelemetryPolicy>)
    PMM_INLINE constexpr bool MemoryManager<TelemetryPolicy, MemoryPolicy>::resize(Allocator& allocator,
                                                                                   size_t newSize) noexcept
    {
        [[maybe_unused]] const auto baseManagerAddress   = reinterpret_cast<uintptr_t>(_buffer);
        [[maybe_unused]] const auto baseAllocatorAddress = reinterpret_cast<uintptr_t>(allocator._buffer);
        PMM_ASSERT_MSG(
            baseAllocatorAddress >= baseManagerAddress &&
                baseAllocatorAddress + allocator._size <= baseManagerAddress + _totalSize,
            "[Memory Manager/Resize]: Cannot resize an allocator that is not allocated from this Memory Manager");

        if (newSize == allocator._size)
        {
            return true;
        }

        const auto resizedBuffer = _internalAllocator.resize(allocator._buffer, newSize);
        if (resizedBuffer == nullptr)
        {
            return false;
        }
        // NOTE: The internal  data will be copied over to the new buffer, but the address of allocation made from
        //       the buffer may not match the original allocation address.
        allocator._buffer = static_cast<uint8_t*>(resizedBuffer);
        allocator._size   = newSize;

        return true;
    }


    template <TelPolicy TelemetryPolicy, MemPolicy MemoryPolicy>
    template <typename Allocator>
        requires PeregrineExternalPoolAllocator<Allocator, TelemetryPolicy>
    PMM_INLINE constexpr bool MemoryManager<TelemetryPolicy, MemoryPolicy>::resize(Allocator& allocator,
                                                                                   size_t newCapacity,
                                                                                   size_t newChunkSize,
                                                                                   size_t newAlignment) noexcept
    {
        [[maybe_unused]] const auto baseManagerAddress   = reinterpret_cast<uintptr_t>(_buffer);
        [[maybe_unused]] const auto baseAllocatorAddress = reinterpret_cast<uintptr_t>(allocator._buffer);
        PMM_ASSERT_MSG(
            baseAllocatorAddress >= baseManagerAddress &&
                baseAllocatorAddress + allocator._size <= baseManagerAddress + _totalSize,
            "[Memory Manager/Resize]: Cannot resize an allocator that is not allocated from this Memory Manager");

        // No need to resize a same size pool
        if (newChunkSize == allocator._chunkSize && newAlignment == allocator._chunkAlignment &&
            newCapacity == allocator._chunkCount)
        {
            return true;
        }

        // [Chunk 0 + Chunk Misalignment][Chunk 1 + Chunk Misalignment]...
        // Hackers Delight [3-2]
        // NOTE: The original equation is (x + 7) & -8, where 8 is the rounding factor.
        //       But MSVC gives warnings about "unary minus applied to unsigned type",
        //       so, we can use ~(chunkAlignment - 1) which gives the same result.
        const auto alignedChunkSize = (newChunkSize + (newAlignment - 1)) & ~(newAlignment - 1);
        const auto totalSize        = alignedChunkSize * newCapacity;

        const auto resizedBuffer = _internalAllocator.resize(allocator._buffer, totalSize);
        if (resizedBuffer == nullptr)
        {
            return false;
        }
        allocator = std::move(Allocator(resizedBuffer, totalSize, newChunkSize, newAlignment));
        return true;
    }

} // namespace pmm
