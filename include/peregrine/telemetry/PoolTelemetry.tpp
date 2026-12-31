#pragma once
/**
 * @file PoolTelemetry.tpp
 * @author Alan Abraham P Kochumon
 * @date Created on: August 03, 2026
 *
 * @brief Implementation of member functions declared in PoolTelemetry.h
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "peregrine/utils/Preprocessors.h"

#include <algorithm>


namespace pgn
{
    PGN_INLINE constexpr PoolTelemetry::PoolTelemetry(const size_t poolSize, const size_t chunkSize,
                                                      const size_t alignment) noexcept
        : _poolSize{ poolSize },
          _realChunkSize{ chunkSize },
          _alignedChunkSize{ chunkSize },
          _alignment{ alignment },
          _maxAllocationCount{ poolSize / chunkSize }
    {}




    PGN_INLINE constexpr void PoolTelemetry::setPadding(const size_t padding) noexcept
    {
        _basePadding        = padding;
        _maxAllocationCount = (_poolSize - _basePadding) / _alignedChunkSize;
    }


    PGN_INLINE constexpr void PoolTelemetry::setAlignedChunkSize(const size_t chunkSize) noexcept
    {
        _alignedChunkSize   = chunkSize;
        _maxAllocationCount = (_poolSize - _basePadding) / _alignedChunkSize;
    }


    PGN_INLINE constexpr void PoolTelemetry::logAlloc() noexcept { _usedAllocationCount++; }


    PGN_INLINE constexpr void PoolTelemetry::logFree() noexcept
    { _usedAllocationCount = _usedAllocationCount == 0 ? 0 : _usedAllocationCount - 1; }


    PGN_INLINE constexpr void PoolTelemetry::logClear() noexcept { _usedAllocationCount = 0; }



    /**************************************
     *              GETTERS               *
     **************************************/

    PGN_INLINE constexpr size_t PoolTelemetry::getPoolSize() const noexcept { return _poolSize; }

    PGN_INLINE constexpr size_t PoolTelemetry::getChunkSize() const noexcept { return _realChunkSize; }

    PGN_INLINE constexpr size_t PoolTelemetry::getAlignedChunkSize() const noexcept { return _alignedChunkSize; }

    PGN_INLINE constexpr size_t PoolTelemetry::getMaxAllocationCount() const noexcept { return _maxAllocationCount; }

    PGN_INLINE constexpr size_t PoolTelemetry::getUsedAllocationCount() const noexcept { return _usedAllocationCount; }

    PGN_INLINE constexpr size_t PoolTelemetry::getFreeAllocationCount() const noexcept
    { return _maxAllocationCount - _usedAllocationCount; }

    PGN_INLINE constexpr size_t PoolTelemetry::getAlignment() const noexcept { return _alignment; }

    PGN_INLINE constexpr size_t PoolTelemetry::getPadding() const noexcept { return _basePadding; }

    PGN_INLINE constexpr size_t PoolTelemetry::getUsedSize() const noexcept
    { return _alignedChunkSize * _usedAllocationCount + _basePadding; }

    PGN_INLINE constexpr size_t PoolTelemetry::getWastedSize() const noexcept
    { return (_alignedChunkSize - _realChunkSize) * _usedAllocationCount + _basePadding; }

    PGN_INLINE constexpr size_t PoolTelemetry::getFreeSize() const noexcept { return _poolSize - getUsedSize(); }

} // namespace pgn
