#pragma once
/**
 * @file Alias.h
 * @author Alan Abraham P Kochumon
 * @date Created on: October 30, 2026
 *
 * @brief Alias for commonly used allocators.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include "peregrine/memory/allocators/Arena.h"
#include "peregrine/memory/allocators/Pool.h"
#include "peregrine/memory/allocators/Stack.h"
#include "peregrine/memory/allocators/TLSF.h"

#include <concepts>
#include <type_traits>


namespace pgn
{
    /// @addtogroup Peregrine_Memory_Alias
    /// @{

    /// @brief Allocator Aliases
    /// @details
    /// * MT<Allocator>        - Guarantees safety in a multithreaded environment.
    /// * SafeMT<Allocator>    - Multithreading support and performs safety checks such as
    ///                          for `nullptr` in Release Mode.
    /// * Local<Allocator>     - Not suited for multithreaded access as the allocations are not synchronized.
    /// * SafeLocal<Allocator> - No MT support but has safety catches in Release Mode.
    ///
    /// @note All allocators are internally managed and has telemetry turned off by default.
    /// @note Regardless of Safety Policy, all allocator are checked for unsafe parameters like `nullptr`s
    ///       with ASSERTS in Debug Mode.

    /// @name Pool
    /// @{
    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using MTPool = Pool<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeMTPool = Pool<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using LocalPool = Pool<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::NoMT>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeLocalPool = Pool<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::NoMT>;

    /// @} Pool



    /// @name Stack
    /// @{

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using MTStack =
        Stack<StackPolicy::Strict, MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeMTStack =
        Stack<StackPolicy::Strict, MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using LocalStack =
        Stack<StackPolicy::Strict, MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::NoMT>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeLocalStack =
        Stack<StackPolicy::Strict, MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::NoMT>;

    /// @} Stack



    /// @name Arena
    /// @{

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using MTArena = Arena<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeMTArena = Arena<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using LocalArena = Arena<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::NoMT>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeLocalArena = Arena<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::NoMT>;

    /// @} Arena



    /// @name TLSF
    /// @{

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using MTTLSF = TLSF<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeMTTLSF = TLSF<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::SpinLock>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using LocalTLSF = TLSF<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Unsafe, mt::MTPolicy::NoMT>;

    template <MemPolicy MemoryPolicy = MemPolicy::Internal, TelPolicy TelemetryPolicy = TelPolicy::Disabled>
    using SafeLocalTLSF = TLSF<MemoryPolicy, TelemetryPolicy, SafeModePolicy::Safe, mt::MTPolicy::NoMT>;

    /// @} TLSF



    /// @name Concepts
    /// @{

    /// @brief Hard constraint for an externally memory-managed Arena allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept ExternalArenaAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalArena<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalArena<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTArena<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTArena<MemPolicy::External, TelemetryPolicy>>;


    /// @brief Hard constraint for an internally memory-managed Arena allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept InternalArenaAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalArena<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalArena<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTArena<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTArena<MemPolicy::Internal, TelemetryPolicy>>;


    /// @brief Hard constraint for Arena allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept ArenaAllocator =
        ExternalArenaAllocator<Alloc, TelemetryPolicy> || InternalArenaAllocator<Alloc, TelemetryPolicy>;


    /// @brief Hard constraint for an externally memory-managed Pool allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept ExternalPoolAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTPool<MemPolicy::External, TelemetryPolicy>>;


    /// @brief Hard constraint for an internally memory-managed Pool allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept InternalPoolAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTPool<MemPolicy::Internal, TelemetryPolicy>>;


    /// @brief Hard constraint for Pool allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept PoolAllocator =
        ExternalPoolAllocator<Alloc, TelemetryPolicy> || InternalPoolAllocator<Alloc, TelemetryPolicy>;


    /// @brief Hard constraint for an externally memory-managed Stack allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept ExternalStackAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalStack<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalStack<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTStack<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTStack<MemPolicy::External, TelemetryPolicy>>;


    /// @brief Hard constraint for an internally memory-managed Stack allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept InternalStackAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalStack<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalStack<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTStack<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTStack<MemPolicy::Internal, TelemetryPolicy>>;


    /// @brief Hard constraint for Stack allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept StackAllocator =
        ExternalStackAllocator<Alloc, TelemetryPolicy> || InternalStackAllocator<Alloc, TelemetryPolicy>;


    /// @brief Hard constraint for an externally memory-managed TLSF allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept ExternalTLSFAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalTLSF<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalTLSF<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTTLSF<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTTLSF<MemPolicy::External, TelemetryPolicy>>;


    /// @brief Hard constraint for an internally memory-managed TLSF allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept InternalTLSFAllocator =
        std::same_as<std::remove_cv_t<Alloc>, LocalTLSF<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeLocalTLSF<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, MTTLSF<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Alloc>, SafeMTTLSF<MemPolicy::Internal, TelemetryPolicy>>;


    /// @brief Hard constraint for TLSF allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept TLSFAllocator =
        ExternalTLSFAllocator<Alloc, TelemetryPolicy> || InternalTLSFAllocator<Alloc, TelemetryPolicy>;


    /// @brief Hard constraint for an externally memory-managed allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept ExternalAllocator =
        ExternalArenaAllocator<Alloc, TelemetryPolicy> || ExternalPoolAllocator<Alloc, TelemetryPolicy> ||
        ExternalStackAllocator<Alloc, TelemetryPolicy> || ExternalTLSFAllocator<Alloc, TelemetryPolicy>;


    /// @brief Hard constraint for an internally memory-managed allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept InternalAllocator =
        InternalArenaAllocator<Alloc, TelemetryPolicy> || InternalPoolAllocator<Alloc, TelemetryPolicy> ||
        InternalStackAllocator<Alloc, TelemetryPolicy> || InternalTLSFAllocator<Alloc, TelemetryPolicy>;


    /// @brief Hard constraint for a Peregrine allocator
    /// @tparam Alloc           Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Alloc, TelPolicy TelemetryPolicy>
    concept PeregrineAllocator = InternalAllocator<Alloc, TelemetryPolicy> || ExternalAllocator<Alloc, TelemetryPolicy>;

    /// @} Concepts

    /// @} Peregrine_Memory_Alias

} // namespace pgn
