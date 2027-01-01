#pragma once
/**
 * @file PoolRegistry.h
 * @author Alan Abraham P Kochumon
 * @date Created on: October 31, 2026
 *
 * @brief Fixed size container for storing objects with minimal fragmentation and O(1) lookups.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include <array>
#include <bit>
#include <cstdint>
#include <cstring>
#include <new>
#include <peregrine/core/Core.h>

namespace pgn
{
    /**
     * @addtogroup Peregrine_Containers
     * @{
     */

    using RegistryBitset = uint64_t; ///< Type used for allocator registry's bitset.


    /**
     * @brief Fixed size container for storing objects with minimal fragmentation and near O(1) lookups.
     *
     * @tparam Klass The stored element type.
     * @tparam Count The number of elements in the storage.
     *               Can be 0 but will have a memory footprint.
     *
     * @note The structure must be externally synchronized.
     */
    template <typename Klass, size_t Count>
    struct PoolRegistry
    {
        /**
         * @brief Reset the registry and clear out all data.
         */
        constexpr void reset() noexcept
        {
            // For a registry reset we can update the bitset to 0xFFFFFFFF
            // indicating all the "slots" are free.
            for (size_t i = 0; i < BITSET_ARRAY_SIZE; ++i)
            {
                _bitset[i] = static_cast<RegistryBitset>(~0ULL);
                std::memset(_data.data(), 0, sizeof(Klass) * Count);
            }
        }

        PoolRegistry() noexcept { reset(); }

        /**
         * @brief Create and initialize an instance of @p Klass type.
         *
         * @note If PGN_REGISTRY_UNSAFE is defined then release builds won't have
         *       empty checks and user will have to do the checks manually.
         * @note The call can trigger assertions if the registry is full.
         *
         * @param args The arguments to the instance.
         *
         * @return A raw pointer to the class instance.
         */
        template <typename... Args>
        [[nodiscard]] constexpr Klass* create(Args&&... args) noexcept
        {
            PGN_ASSERT_MSG(!full(), "[Pool Registry]: No free space left in pool for allocations");
#ifndef PGN_REGISTRY_UNSAFE
            // Only return a nullptr if the size is zero is no nullptr is
            if (full())
            {
                return nullptr;
            }
#endif
            // Get the index of the next free block
            const auto blockIdx = _getNextIndex();
            // Map pure block index to a proper memory location index.
            const auto trueIdx = blockIdx * sizeof(Klass);
            // Example:
            // For a Registry of 8 blocks we'll have indices from 0 to 7.
            // Assume Klass is 4 bytes; then, our stride is 4.
            // Therefore, the indices into the block will be 0, 4, 8, and so on or blockIndex * sizeof(Klass).
            return new (&_data[trueIdx]) Klass(std::forward<Args>(args)...);
        }


        /**
         * @brief Destroy the object allocate with @ref create and free the memory.
         * @note  The method will call the object's destructor.
         *
         * @param pKlass The class instance to free.
         */
        constexpr void free(const Klass* pKlass) noexcept
        {
            // Call the dtor if the klass is not trivially destructible.
            if constexpr (!std::is_trivially_destructible_v<Klass>)
            {
                pKlass->~Klass();
            }

            // For freeing an instance we can get the bitset index from the memory address
            // The compute a mask as well as the index of the arrays that bitset is a part of
            // and then invert the bit at that location to 1 to indicate a free.

            // Calculate the true offset for the class's pointer
            const auto trueIdx = reinterpret_cast<uintptr_t>(pKlass) - reinterpret_cast<uintptr_t>(_data.data());
            // Use the size of the class to compute the bitset
            // Optimization: If the Klass has a size of power of 2, then we can use shifts instead of pure division
            size_t bitsetIdx;
            if constexpr (std::has_single_bit(sizeof(Klass)))
            {
                bitsetIdx = trueIdx >> std::countr_zero(sizeof(Klass)); // NOLINT
            }
            else
            {
                bitsetIdx = trueIdx / sizeof(Klass);
            }
            // Since size of bitset type is always a power of 2 we can use shifting for division and modulo arithmetic
            constexpr auto typeSizeInBits = sizeof(RegistryBitset) * 8;
            // To divide by power of 2, we need to get the n(typeSizeBitPosition) from 2^n.
            constexpr auto typeSizeBitPosition = std::countr_zero(typeSizeInBits);
            const auto arrIdx                  = bitsetIdx >> typeSizeBitPosition; // NOLINT
            // Modulo: x & (n - 1) (where n is the divisor)
            const auto trueBitIdx = bitsetIdx & (typeSizeInBits - 1);
            // std::cout << std::format("Trying to free [{}] | {}", arrIdx, trueBitIdx) << std::endl;

            const auto mask = 0x8000000000000000ULL >> trueBitIdx;
            _bitset[arrIdx] |= mask; // Mark the bit as free.
        }


        /**
         * @brief Get the number of elements in the registry.
         */
        [[nodiscard]] constexpr size_t size() const noexcept
        {
            size_t size = 0;
            PEREGRINE_LOOP_UNROLL()
            for (const auto bits : _bitset)
            {
                // sizeof(Bitset in bits) - Number of ones in the current bitset
                // gives the number of 0s or used spaces.
                size += sizeof(RegistryBitset) * 8 - std::popcount(bits);
            }
            return size;
        }


        /**
         * @brief Get the total number of elements the container is able to hold.
         */
        [[nodiscard]] static constexpr size_t capacity() noexcept { return Count; }


        /**
         * @brief Returns whether the Registry has no elements.
         */
        [[nodiscard]] constexpr bool empty() const noexcept
        {
            bool isEmpty = true;
            PEREGRINE_LOOP_UNROLL()
            for (size_t i = 0; i < BITSET_ARRAY_SIZE; ++i)
            {
                isEmpty = isEmpty && _bitset[i] == static_cast<RegistryBitset>(~0ULL);
            }
            return isEmpty;
        }


        /**
         * @brief Returns whether the registry has no storage left.
         */
        [[nodiscard]] constexpr bool full() const noexcept
        {
            bool isFull = true;
            PEREGRINE_LOOP_UNROLL()
            for (size_t i = 0; i < BITSET_ARRAY_SIZE; ++i)
            {
                isFull = isFull && _bitset[i] == 0;
            }
            return isFull;
        }


    private:
        /**
         * @brief Returns the next free index and mark it as used.
         * @return The next free block index; not the pure offset for memory location.
         */
        [[nodiscard]] constexpr size_t _getNextIndex() noexcept
        {
            constexpr size_t fullZero = sizeof(RegistryBitset) * 8; // 64 for a 64-bit integral indicating full zeros;
            size_t idx                = fullZero;

            // NOTE: Add idx as a iteration pass can create unpredictability and the compiler may not unroll
            //       the loop.
            // NOTE: Bitset's LSB is the 0th bit of the value at zeroth index.
            size_t i = 0;
            PEREGRINE_LOOP_UNROLL()
            for (; i < BITSET_ARRAY_SIZE && idx == fullZero; ++i)
            {
                // Get the minimum index from the bit set block where there is a 1(free slot)
                idx = std::min<size_t>(std::countl_zero(_bitset[i]), idx);
                // Invert the mask to mark the slot as used
                _bitset[i] &= ~(0x8000000000000000ULL >> idx);
            }

            // Offset the index by the block size.
            idx += sizeof(RegistryBitset) * 8 * (i - 1);

            return idx;
        }

    private:
        static constexpr size_t BIT = sizeof(RegistryBitset) * 8;
        /// Count clamped to a minimum of 1 to prevent zero-sized array in struct/union error.
        static constexpr size_t MIN_COUNT = (Count == 0) ? 1 : Count;
        /// Array size for storing the bitsets.
        static constexpr size_t BITSET_ARRAY_SIZE = (MIN_COUNT + BIT - 1) / BIT;

        alignas(Klass) std::array<uint8_t, sizeof(Klass) * MIN_COUNT> _data{}; /// Storage
        std::array<RegistryBitset, BITSET_ARRAY_SIZE> _bitset{};               /// Bitset
    };
    /** @} */

} // namespace pgn
