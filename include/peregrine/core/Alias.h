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

#include "peregrine/allocators/Arena.h"
#include "peregrine/allocators/Pool.h"
#include "peregrine/allocators/Stack.h"
#include "peregrine/allocators/TLSF.h"

#include <concepts>
#include <type_traits>


namespace pmm
{
    /// @addtogroup Peregrine_Alias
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




    /// @brief Hard constraint for an externally memory-managed Peregrine allocator
    /// @tparam Allocator       Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Allocator, TelPolicy TelemetryPolicy>
    concept PeregrineExternalAllocator =
        std::same_as<std::remove_cv_t<Allocator>, LocalArena<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalArena<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTArena<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTArena<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, LocalStack<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalStack<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTStack<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTStack<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, LocalPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, LocalTLSF<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalTLSF<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTTLSF<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTTLSF<MemPolicy::External, TelemetryPolicy>>;


    /// @brief Hard constraint for an internally memory-managed Peregrine allocator
    /// @tparam Allocator       Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Allocator, TelPolicy TelemetryPolicy>
    concept PeregrineInternalAllocator =
        std::same_as<std::remove_cv_t<Allocator>, LocalArena<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalArena<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTArena<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTArena<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, LocalStack<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalStack<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTStack<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTStack<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, LocalPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, LocalTLSF<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalTLSF<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTTLSF<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTTLSF<MemPolicy::Internal, TelemetryPolicy>>;


    /// @brief Hard constraint for an externally memory-managed Peregrine pool allocator
    /// @tparam Allocator       Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Allocator, TelPolicy TelemetryPolicy>
    concept PeregrineExternalPoolAllocator =
        std::same_as<std::remove_cv_t<Allocator>, LocalPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTPool<MemPolicy::External, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTPool<MemPolicy::External, TelemetryPolicy>>;


    /// @brief Hard constraint for an internally memory-managed Peregrine pool allocator
    /// @tparam Allocator       Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Allocator, TelPolicy TelemetryPolicy>
    concept PeregrineInternalPoolAllocator =
        std::same_as<std::remove_cv_t<Allocator>, LocalPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeLocalPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, MTPool<MemPolicy::Internal, TelemetryPolicy>> ||
        std::same_as<std::remove_cv_t<Allocator>, SafeMTPool<MemPolicy::Internal, TelemetryPolicy>>;


    /// @brief Hard constraint for a Peregrine allocator
    /// @tparam Allocator       Allocator.
    /// @tparam TelemetryPolicy Telemetry Policy.
    template <typename Allocator, TelPolicy TelemetryPolicy>
    concept PeregrineAllocator = PeregrineInternalAllocator<Allocator, TelemetryPolicy> ||
        PeregrineExternalAllocator<Allocator, TelemetryPolicy>;


    /// @} Peregrine_Alias

} // namespace pmm
