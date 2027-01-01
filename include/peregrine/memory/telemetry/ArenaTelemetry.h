#pragma once
/**
 * @file ArenaTelemetry.h
 * @author Alan Abraham P Kochumon
 * @date Created on: May 30, 2026
 *
 * @brief Define structures and methods for Arena allocators telemetry collection.
 *
 * @note Telemetry is off by default and requires `ENABLE_PEREGRINE_TELEMETRY` macro defined to enable telemetry.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "peregrine/memory/allocators/Policy.h"

#include <cstddef>
#include <type_traits>

namespace pgn
{
    /// @ingroup Peregrine_Memory_Telemetry
    /// Telemetry for @ref Arena allocator.
    struct ArenaTelemetry
    {
        /**
         * @brief Initialize a new Arena telemetry instance with the current arena size.
         *
         * @param[in] size The size of the Arena.
         */
        [[nodiscard]] explicit constexpr ArenaTelemetry(size_t size) noexcept;


        /**
         * @brief Update the current arena usage.
         *
         * @note The function expects the size of current allocation, not the size of the arena's buffer,
         *       or the current offset.
         * @note The size is inclusive of padding.
         *
         * @param[in] allocatedByteSize The byte allocated in the current allocation call of the arena.
         */
        constexpr void logAllocationUsage(size_t allocatedByteSize) noexcept;


        /**
         * @brief Update the current arena padding usage.
         *
         * @param[in] padding The amount of padding used for the allocation.
         */
        constexpr void logPaddingUsage(size_t padding) noexcept;


        /**
         * @brief Update the current minimum usage with @p usage if it is lower than the recorded minimum.
         * @param usage The new minimum usage.
         */
        constexpr void logMinUsage(size_t usage) noexcept;


        /**
         * @brief Update the current peak usage with @p usage if it is higher than the recorded peak.
         * @param usage The new peak usage.
         */
        constexpr void logPeakUsage(size_t usage) noexcept;


        /**
         * @brief Reset the currentUsage, while preserving the peak and minimum usage.
         */
        constexpr void resetCurrentUsage() noexcept;


        /**
         * @brief Update the telemetry usage statistics to zero.
         */
        constexpr void resetTelemetry() noexcept;


        /**
         * @brief Get the size of the arena.
         */
        [[nodiscard]] constexpr size_t getArenaSize() const noexcept;


        /**
         * @brief Get the free memory usage of the arena.
         */
        [[nodiscard]] constexpr size_t getFreeSize() const noexcept;


        /**
         * @brief Get the total padding used in the arena.
         */
        [[nodiscard]] constexpr size_t getTotalPadding() const noexcept;


        /**
         * @brief Get the current memory usage of the arena.
         *
         * @note Size is inclusive of padding.
         */
        [[nodiscard]] constexpr size_t getUsedSize() const noexcept;


        /**
         * @brief Get the all-time minimum memory usage of the arena.
         *
         * @note Size is inclusive of padding.
         */
        [[nodiscard]] constexpr size_t getMinUsage() const noexcept;


        /**
         * @brief Get the all-time maximum memory usage of the arena.
         *
         * @note Size is inclusive of padding.
         */
        [[nodiscard]] constexpr size_t getPeakUsage() const noexcept;

    private:
        size_t _currentUsage{ 0 };
        size_t _peakUsage{ 0 };
        size_t _totalPadding{ 0 };
        size_t _minUsage;
        size_t _arenaSize;
    };


    /**
     * @ingroup Peregrine_Memory_Telemetry
     * @brief Arena telemetry used when telemetry policy is set to @p pgn::TelPolicy::Disabled.
     */
    struct DummyArenaTelemetry
    {
        // NOLINTBEGIN
        [[nodiscard]] explicit constexpr DummyArenaTelemetry(size_t) noexcept {}
        constexpr void logAllocationUsage(size_t) noexcept {}
        constexpr void logPaddingUsage(size_t) noexcept {}
        constexpr void logMinUsage(size_t) noexcept {}
        constexpr void logPeakUsage(size_t) noexcept {}
        constexpr void resetCurrentUsage() noexcept {}
        constexpr void resetTelemetry() noexcept {}
        [[nodiscard]] constexpr size_t getArenaSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getFreeSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getTotalPadding() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getUsedSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getMinUsage() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getPeakUsage() const noexcept { return 0; }
        // NOEND
    };


    /**
     * @ingroup Peregrine_Memory_Telemetry
     * @brief Define the type of arena telemetry based on the current telemetry policy.
     *
     * @tparam Policy Telemetry Policy used by the arena.
     */
    template <TelPolicy Policy>
    using ArenaTelemetryType = std::conditional_t<Policy == TelPolicy::Disabled, DummyArenaTelemetry, ArenaTelemetry>;


    /**
     * @ingroup Peregrine_Memory_Telemetry
     * @brief Get a telemetry instance depending on the telemetry policy in use by the target arena.
     * @tparam Policy The Telemetry policy in use by the target arena.
     *
     * @param[in] arenaSize  The size of the Arena.
     *
     * @return An arena telemetry instance suited for the telemetry policy.
     */
    template <TelPolicy Policy>
    constexpr ArenaTelemetryType<Policy> getArenaTelemetryInstance(const size_t arenaSize) noexcept
    {
        if constexpr (Policy == TelPolicy::Disabled)
        {
            return DummyArenaTelemetry(arenaSize);
        }
        else
        {
            return ArenaTelemetry(arenaSize);
        }
    }

} // namespace pgn


#include "ArenaTelemetry.tpp"
