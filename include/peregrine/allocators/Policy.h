#pragma once
/**
 * @file Policy.h
 * @author Alan Abraham P Kochumon
 * @date Created on: July 11, 2026
 *
 * @brief Ownership policies and strategies used by allocators for changing internal behavior.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include <concepts>
#include <cstdint>
#include <span>

namespace pmm
{
    /**
     * @addtogroup Peregrine_Policy
     * @{
     */

    /// @brief Stack allocator type.
    enum class StackPolicy : uint8_t
    {
        Loose, /// Stack with minimal memory footprint.
        Strict /// Stack with full LIFO compliance. Uses more memory than @ref StackPolicy::Loose.
    };


    /// @brief Allocator Telemetry configuration.
    enum class TelPolicy : uint8_t
    {
        Enabled,
        Disabled
    };


    /// @brief Allocator memory ownership configuration.
    enum class MemPolicy : uint8_t
    {
        Internal, ///< Memory buffer is owned by the allocator. Lifecycle is managed by allocator.
        External  ///< Memory buffer needs to be provided by used.
    };


    /// @brief Allocator safety policy configuration.
    enum class SafeModePolicy : uint8_t
    {
        Safe,  ///< Policy for safe allocator. Recommended for allocations/deallocation where validation is required.
        Unsafe ///< Policy for unsafe allocator. Faster due to lack of safe guardrails like nullptr checking.
    };


    /// @brief Concept defining a monotonic allocator (Allocator with no free).
    /// @relatedalso BaseAllocator
    /// @relatedalso FullAllocator
    template <typename Alloc>
    concept MonotonicAllocator =
        requires(Alloc allocator, size_t size, size_t newSize, size_t alignment, size_t count, void* pMemory) {
            { allocator.malloc(size, alignment) } noexcept -> std::same_as<void*>;
            { allocator.calloc(count, size) } noexcept -> std::same_as<void*>;
            { allocator.resize(pMemory, size, newSize, alignment) } noexcept -> std::same_as<void*>;
            { allocator.clear() } noexcept;
        };


    /// @brief Concept defining a basic allocator.
    /// @note All allocators may not have implement all the methods.
    ///       Eg: Arena doesn't have a `mfree` or `free` methods.
    /// @relatedalso FullAllocator
    /// @relatedalso MonotonicAllocator
    template <typename Alloc>
    concept BaseAllocator =
        requires(Alloc allocator, size_t size, size_t newSize, size_t alignment, size_t count, void* pMemory) {
            { allocator.malloc(size, alignment) } noexcept -> std::same_as<void*>;
            { allocator.calloc(count, size) } noexcept -> std::same_as<void*>;
            { allocator.resize(pMemory, size, newSize, alignment) } noexcept -> std::same_as<void*>;
            { allocator.mfree(pMemory, size) } noexcept;
            { allocator.clear() } noexcept;
        };


    /// @brief Concept defining an allocator with all the expected features.
    /// @note Like @ref BaseAllocator, some features or functions may be disabled in implementation.
    /// @relatedalso BaseAllocator
    /// @relatedalso MonotonicAllocator
    template <typename Alloc, typename T, typename... Args>
    concept FullAllocator = BaseAllocator<Alloc> &&
        requires(Alloc allocator, Args... args, T* pKlass, size_t size, size_t count, std::span<T> vector) {
            { allocator.template alloc<T>(std::forward<Args>(args)...) } noexcept -> std::same_as<T*>;
            { allocator.free(pKlass) } noexcept;
            { allocator.template allocV<T>(count) } noexcept -> std::same_as<std::span<T>>;
            { allocator.freeV(vector) } noexcept;
        };

    /** @} */

} // namespace pmm
