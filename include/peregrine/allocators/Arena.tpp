#pragma once
/**
 * @file Arena.tpp
 * @author Alan Abraham P Kochumon
 * @date Created on: May 02, 2026
 *
 * @brief Implementation for Linear/Arena allocator member functions defined in
 *        Arena.h
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "../memory/Memory.h"

#include <bit>
#include <cstring>
#include <span>
#include <utility>

namespace pmm
{

    /**************************************
     *           CONSTRUCTORS             *
     **************************************/

    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::Arena(
        const size_t arenaSize) noexcept
        requires(MemoryPolicy == MemPolicy::Internal)
        : _buffer(static_cast<uint8_t*>(memAlloc(arenaSize))),
          _arenaSize(arenaSize),
          _offset(0),
          _prevOffset(0),
          _telemetry{ getArenaTelemetryInstance<TelemetryPolicy>(arenaSize) },
          _mutex{}
    { PMM_ASSERT_MSG(arenaSize > 0, "Cannot allocate zero size arena"); }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::Arena(
        void* pBuffer, const size_t bufferSize) noexcept
        requires(MemoryPolicy == MemPolicy::External)
        : _buffer(static_cast<uint8_t*>(pBuffer)),
          _arenaSize(bufferSize),
          _offset(0),
          _prevOffset(0),
          _telemetry{ getArenaTelemetryInstance<TelemetryPolicy>(bufferSize) },
          _mutex{}
    {
        PMM_ASSERT_MSG(pBuffer != nullptr, "Backing buffer cannot be a nullptr");
        PMM_ASSERT_MSG(bufferSize > 0, "Cannot allocate zero size arena");
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::~Arena() noexcept
        requires(MemoryPolicy == MemPolicy::Internal)
    { memFree(_buffer, _arenaSize); }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::Arena(
        Arena&& arena) noexcept
        : _buffer{ std::exchange(arena._buffer, nullptr) },
          _arenaSize{ arena._arenaSize },
          _offset{ arena._offset },
          _prevOffset{ arena._prevOffset },
          _telemetry{ arena._telemetry },
          _mutex{}
    {}


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>& Arena<
        MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::operator=(Arena&& arena) noexcept
    {
        // For self assignment return the current arena.
        if (this == &arena)
        {
            return *this;
        }

        if constexpr (MemoryPolicy == MemPolicy::Internal)
        {
            memFree(_buffer, _arenaSize);
        }

        // Move the data members and null-out the moved data members.
        _buffer     = std::exchange(arena._buffer, nullptr);
        _offset     = arena._offset;
        _prevOffset = arena._prevOffset;
        _arenaSize  = arena._arenaSize;
        _telemetry  = std::exchange(arena._telemetry, getArenaTelemetryInstance<TelemetryPolicy>(_arenaSize));
        return *this;
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr size_t Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::freeSize()
        const noexcept
    { return _arenaSize - _offset; }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr size_t Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::usedSize()
        const noexcept
    { return _offset; }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE constexpr size_t Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::size()
        const noexcept
    { return _arenaSize; }


    /**
     * Align the "base address" of the arena's next allocation to @p alignment.
     * @param alignment The alignment to which the offset + base address is aligned to.
     */
    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::_alignForward(
        const size_t alignment) noexcept
    {
        // To make sure alignment is the power of 2
        PMM_ASSERT_MSG(std::has_single_bit(alignment), "Alignment must be a power of 2");
        // Base address of the pointer
        const auto absoluteBaseAddress = reinterpret_cast<uintptr_t>(_buffer);

        // Current memory address
        const auto absoluteAddress = absoluteBaseAddress + _offset;
        const auto misalignment    = absoluteAddress & (alignment - 1);
        // & (alignment - 1) skips the need for branching since
        // we are masking-off bits greater than or equal to alignment.
        // So, when we hit a misalignment of 0, and the result of subtraction go to alignment,
        // essentially cancelling it out to 0
        // E.g: 64 -> 1 0 0 0 0 0 0 (Alignment)
        //      63 -> 0 1 1 1 1 1 1 (Mask)
        //
        //      24 -> 0 0 1 1 0 0 0 (Padding Required)
        //      24 -> 0 0 1 1 0 0 0 (Offset Increment)
        //
        //      64 -> 1 0 0 0 0 0 0 (Padding Required)
        //       0 -> 0 0 0 0 0 0 0 (Offset Increment)
        const auto padding = (alignment - misalignment) & (alignment - 1);
        _telemetry.logPaddingUsage(padding);
        _offset += padding;
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void* Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::malloc(
        const size_t size, const size_t alignment) noexcept
    {
        if constexpr (MultithreadingPolicy == mt::MTPolicy::SpinLock)
        {
            [[maybe_unused]] mt::LockGuard guard(_mutex);
            return _mallocInternal(size, alignment);
        }
        else
        {
            return _mallocInternal(size, alignment);
        }
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void* Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::calloc(
        const size_t count, const size_t size) noexcept
    {
        PMM_ASSERT_MSG(size * count <= freeSize(), "[Arena]: Exceeded allocation capacity.");
        const auto pRaw = malloc(size * count);
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (pRaw == nullptr)
            {
                return nullptr;
            }
        }
        std::memset(pRaw, 0, count * size);
        return pRaw;
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    template <typename T, typename... Args>
    PMM_INLINE T* Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::alloc(Args... args) noexcept
    {
        // Allocate memory in the arena.
        void* pRaw = malloc(sizeof(T), alignof(T));
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (pRaw == nullptr)
            {
                return nullptr;
            }
        }


        // Instantiate the object with arguments.
        return new (pRaw) T(std::forward<Args>(args)...);
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    template <typename T>
    PMM_INLINE std::span<T> Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::allocV(
        size_t count) noexcept
    {
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (_offset + sizeof(T) * count > _arenaSize)
            {
                return std::span<T>();
            }
        }
        // Allocate the raw memory and wrap it in a span
        return std::span<T>(static_cast<T*>(malloc(sizeof(T) * count, alignof(T))), count);
    }

    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::clear() noexcept
    {
        _offset     = 0;
        _prevOffset = _offset;

        _telemetry.resetCurrentUsage();
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::zeroOut() const noexcept
    { std::memset(_buffer, 0, _arenaSize); }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void* Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::resize(
        void* pOldMemory, const size_t oldSize, const size_t newSize, const size_t alignment) noexcept
    {
        PMM_ASSERT_MSG(pOldMemory != nullptr, "Cannot resize a nullptr. Use alloc* variants for fresh allocations.");
        PMM_ASSERT_MSG(oldSize != 0, "Cannot resize 0 bytes of memory.");
        PMM_ASSERT_MSG(newSize != 0, "Cannot resize to 0 bytes. Arena does not support individual frees.");

        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (pOldMemory == nullptr || oldSize == 0 || newSize == 0 || !std::has_single_bit(alignment))
            {
                return nullptr;
            }
        }

        // If the new size is smaller than the old size
        // No resizing required
        if (oldSize >= newSize)
        {
            return pOldMemory;
        }

        if constexpr (MultithreadingPolicy == mt::MTPolicy::SpinLock)
        {
            [[maybe_unused]] mt::LockGuard guard(_mutex);
            return _resizeInternal(pOldMemory, oldSize, newSize, alignment);
        }
        else
        {
            return _resizeInternal(pOldMemory, oldSize, newSize, alignment);
        }
    }


    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void* Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::resizeFast(
        const void* pOldMemory, const size_t oldSize, const size_t newSize, const size_t alignment)
    {
        PMM_ASSERT_MSG(
            pOldMemory != nullptr,
            "Cannot resize a nullptr. If you want to allocate memory, use alloc<Type>, allocBytes, or allocV instead.");
        PMM_ASSERT_MSG(oldSize != 0, "Cannot resize 0 bytes of memory.");
        PMM_ASSERT_MSG(newSize != 0, "Cannot resize to 0 size. Use `free` to deallocate memory.");
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (pOldMemory == nullptr || oldSize == 0 || newSize == 0 || !std::has_single_bit(alignment))
            {
                return nullptr;
            }
        }

        const auto newPtr = malloc(newSize, alignment);
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (newPtr == nullptr)
            {
                return nullptr;
            }
        }
        memmove(newPtr, pOldMemory, oldSize);
        return newPtr;
    }



    /// +---------------------------------------------------------------------------------------+
    /// |                                HELPER METHODS                                         |
    /// +---------------------------------------------------------------------------------------+

    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>
    PMM_INLINE void* Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::_mallocInternal(
        const size_t size, const size_t alignment) noexcept
    {
        _alignForward(alignment);
        PMM_ASSERT_MSG(size > 0 && _arenaSize >= _offset + size, "Arena: Not Enough Memory");
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (size == 0 || _offset + size > _arenaSize)
            {
                return nullptr;
            }
        }

        void* ptr   = &_buffer[_offset];
        _prevOffset = _offset;
        _offset += size;

        // Update the telemetry usage
        _telemetry.logAllocationUsage(size);

        return ptr;
    }
    template <MemPolicy MemoryPolicy, TelPolicy TelemetryPolicy, SafeModePolicy SafeMode,
              mt::MTPolicy MultithreadingPolicy>


    PMM_INLINE void* Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>::_resizeInternal(
        void* pOldMemory, const size_t oldSize, const size_t newSize, const size_t alignment) noexcept
    {
        // Check whether the old memory is the last allocation we made
        const auto allocationAddress    = reinterpret_cast<uintptr_t>(pOldMemory);
        const auto lastAllocatedAddress = reinterpret_cast<uintptr_t>(_buffer) + _prevOffset;
        const auto offsetDiff           = newSize - oldSize;

        // Lastest allocation safe check
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (allocationAddress == lastAllocatedAddress && _offset + offsetDiff > _arenaSize)
            {
                return nullptr;
            }
        }
        // If there is enough memory in the arena to "expand" last allocation
        // expand the offset to the difference between new size and old size
        if (allocationAddress == lastAllocatedAddress && _arenaSize >= _offset + offsetDiff)
        {
            _offset += offsetDiff;
            // Update the telemetry to include the difference
            _telemetry.logAllocationUsage(offsetDiff);
            _telemetry.logMinUsage(newSize);
            _telemetry.logPeakUsage(newSize);

            return pOldMemory;
        }

        // The memory exists else where in the arena, so create a new byte chunk
        // copy the existing data and return it
        // @note: This leaves a "hole" where the previous allocation was
        PMM_ASSERT_MSG(_arenaSize >= _offset + newSize, "Not enough memory for resize");
        if constexpr (SafeMode == SafeModePolicy::Safe)
        {
            if (_offset + newSize > _arenaSize)
            {
                return nullptr;
            }
        }

        void* pNewLocation = _mallocInternal(newSize, alignment);
        memmove(pNewLocation, pOldMemory, oldSize);
        return pNewLocation;
    }

} // namespace pmm
