#pragma once
/**
 * @file TempArena.h
 * @author Alan Abraham P Kochumon
 * @date Created on: May 30, 2026
 *
 * @brief Temporary arena for memory save points.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "Arena.h"

#include <cstdint>

namespace pgn
{

    /**
     * @ingroup Peregrine_Allocators
     *
     * @brief A lightweight, RAII-based scratch pad for temporary allocations.
     *        TempArena does NOT allocate OS memory. It acts as a bookmark for an existing
     *        Arena. When the TempArena goes out of scope, it automatically rewinds the
     *        backing Arena's offsets to their exact state at the moment of creation,
     *        instantly "freeing" all memory allocated during its lifetime.
     *
     * @warning You MUST assign this to a named local variable to maintain its scope.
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
    struct [[nodiscard]] TempArena
    {
        Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>* targetArena;
        size_t prevOffset, currentOffset;

        /**
         * @brief Create a temporary snapshot of the @p arena.
         *
         * @param pArena The arena to take a snapshot of.
         */
        [[nodiscard]] explicit constexpr TempArena(
            Arena<MemoryPolicy, TelemetryPolicy, SafeMode, MultithreadingPolicy>* pArena) noexcept;


        /**
         * @brief Delete the arena snapshot and restore the arena's state to the last known state.
         */
        constexpr ~TempArena() noexcept;


        /**
         * @copydoc pgn::Arena::malloc(size_t, size_t)
         */
        [[nodiscard]] void* malloc(size_t bytes, size_t alignment = sizeof(void*)) const noexcept;


        /**
         * @copydoc pgn::Arena::calloc(size_t, size_t)
         */
        [[nodiscard]] void* calloc(size_t count, size_t size) const noexcept;


        /**
         *  @copydoc pgn::Arena::alloc(Args...)
         */
        template <typename T, typename... Args>
        [[nodiscard]] constexpr T* alloc(Args... args) noexcept;


        /**
         *  @copydoc pgn::Arena::allocV(size_t)
         */
        template <typename T>
        [[nodiscard]] constexpr std::span<T> allocV(size_t count) noexcept;
    };

    /** @} */

} // namespace pgn


#include "TempArena.tpp"
