#pragma once
/**
 * @file PoolTelemetry.h
 * @author Alan Abraham P Kochumon
 * @date Created on: July 24, 2026
 *
 * @brief Define structures and methods for stack allocator's telemetry collection.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "peregrine/memory/allocators/Policy.h"

#include <cstddef>


namespace pgn
{
    /// @ingroup Peregrine_Telemetry
    /// Telemetry for @ref Pool allocator.
    struct PoolTelemetry
    {

        /**
         * @brief Initialize a Pool Telemetry instance.
         *
         * @param[in] poolSize  The size of the pool.
         * @param[in] chunkSize The size of the chunk prior to alignment.
         * @param[in] alignment The byte alignment of the pool.
         *
         */
        [[nodiscard]] explicit constexpr PoolTelemetry(size_t poolSize, size_t chunkSize, size_t alignment) noexcept;


        /**
         * @brief Get the size of the pool allocator.
         */
        [[nodiscard]] constexpr size_t getPoolSize() const noexcept;


        /**
         * @brief Get the unaligned chunk/fragment size of each pool allocation.
         * @note This is the raw values requested by the user. For chunkSize aligned with pool's default alignment
         *       use @ref getAlignedChunkSize()
         *
         * @relatedalso getAlignedChunkSize()
         */
        [[nodiscard]] constexpr size_t getChunkSize() const noexcept;


        /**
         * @brief Get the aligned chunk/fragment size of each pool allocation.
         *
         * @relatedalso getAlignedChunkSize()
         */
        [[nodiscard]] constexpr size_t getAlignedChunkSize() const noexcept;


        /**
         * @brief Get the maximum number of chunks/fragments in the pool.
         *
         * @relatedalso getUsedAllocationCount()
         * @relatedalso getFreeAllocationCount()
         */
        [[nodiscard]] constexpr size_t getMaxAllocationCount() const noexcept;


        /**
         * @brief Get the number of used chunks/fragments in the pool.
         *
         * @relatedalso getMaxAllocationCount()
         * @relatedalso getFreeAllocationCount()
         */
        [[nodiscard]] constexpr size_t getUsedAllocationCount() const noexcept;


        /**
         * @brief Get the number of free chunks/fragments in the pool.
         *
         * @relatedalso getMaxAllocationCount()
         * @relatedalso getUsedAllocationCount()
         */
        [[nodiscard]] constexpr size_t getFreeAllocationCount() const noexcept;


        /**
         * @brief Get the pool's base alignment.
         */
        [[nodiscard]] constexpr size_t getAlignment() const noexcept;


        /**
         * @brief Get the padding applied to the pool buffer to ensure alignment.
         */
        [[nodiscard]] constexpr size_t getPadding() const noexcept;


        /**
         * @brief Get the used size of the pool.
         *
         * @return The total used size with padding, for both the pool and chunks, if any.
         *
         * @relatedalso getWastedSize()
         * @relatedalso getFreeSize()
         */
        [[nodiscard]] constexpr size_t getUsedSize() const noexcept;


        /**
         * @brief Get the total space wasted for padding.
         *
         * @relatedalso getUsedSize()
         * @relatedalso getFreeSize()
         */
        [[nodiscard]] constexpr size_t getWastedSize() const noexcept;


        /**
         * @brief Get the total free size of the pool.
         *
         * @relatedalso getUsedSize()
         * @relatedalso getWastedSize()
         */
        [[nodiscard]] constexpr size_t getFreeSize() const noexcept;


        /**
         * @brief Update the telemetry's padding with the new @p padding.
         * @param padding The padding to update with.
         */
        constexpr void setPadding(size_t padding) noexcept;


        /**
         * @brief Update the telemetry's aligned chunk size with @p chunkSize.
         *
         * @note This will not update the real chunk size, as telemetry considers them as two different property.
         *
         * @param chunkSize The aligned chunk size.
         */
        constexpr void setAlignedChunkSize(size_t chunkSize) noexcept;

        /**
         * @brief Log a chunk allocation in the pool
         */
        constexpr void logAlloc() noexcept;


        /**
         * @brief Logs a chunk free in the pool
         */
        constexpr void logFree() noexcept;


        /**
         * @brief Logs an pool clear, resetting all properties to default.
         */
        constexpr void logClear() noexcept;


    private:
        size_t _poolSize{}, _realChunkSize{}, _alignedChunkSize{}, _basePadding{}, _alignment{};
        size_t _maxAllocationCount{}, _usedAllocationCount{};
    };


    /**
     * @ingroup Peregrine_Telemetry
     * @brief Pool Telemetry used when telemetry policy is set to @p pgn::TelPolicy::Disabled.
     */
    struct DummyPoolTelemetry
    {
        // NOLINTBEGIN
        [[nodiscard]] explicit constexpr DummyPoolTelemetry(size_t, size_t, size_t) noexcept {}
        [[nodiscard]] constexpr size_t getPoolSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getChunkSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getAlignedChunkSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getMaxAllocationCount() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getUsedAllocationCount() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getFreeAllocationCount() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getAlignment() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getPadding() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getUsedSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getWastedSize() const noexcept { return 0; }
        [[nodiscard]] constexpr size_t getFreeSize() const noexcept { return 0; }
        constexpr void setPadding(size_t) noexcept {}
        constexpr void setAlignedChunkSize(size_t) noexcept {}
        constexpr void logAlloc() noexcept {}
        constexpr void logFree() noexcept {}
        constexpr void logClear() noexcept {}
        // NOLINTEND
    };

    /**
     * @ingroup Peregrine_Telemetry
     * @brief Define the type of pool telemetry based on the current telemetry policy.
     *
     * @tparam Policy Telemetry Policy used by the pool.
     */
    template <TelPolicy Policy>
    using PoolTelemetryType = std::conditional_t<Policy == TelPolicy::Disabled, DummyPoolTelemetry, PoolTelemetry>;



    /**
     * @ingroup Peregrine_Telemetry
     * @brief Get a telemetry instance depending on the telemetry policy in use by the target pool.
     *
     * @tparam Policy The Telemetry policy in use by the target pool.
     *
     * @param[in] poolSize  The size of the Pool.
     * @param[in] chunkSize The size of the chunk prior to alignment.
     * @param[in] alignment The byte alignment of the pool.
     *
     * @return A pool telemetry instance suited for the telemetry policy.
     */
    template <TelPolicy Policy>
    constexpr PoolTelemetryType<Policy> getTelemetryInstance(const size_t poolSize, const size_t chunkSize,
                                                             const size_t alignment) noexcept
    {
        if constexpr (Policy == TelPolicy::Disabled)
        {
            return DummyPoolTelemetry(poolSize, chunkSize, alignment);
        }
        else
        {
            return PoolTelemetry(poolSize, chunkSize, alignment);
        }
    }

    /** @} */

} // namespace pgn


#include "PoolTelemetry.tpp"
