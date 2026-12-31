#pragma once
/**
 * @file StackTelemetry.tpp
 * @author Alan Abraham P Kochumon
 * @date Created on: July 24, 2026
 *
 * @brief Implementation of member functions declared in StackTelemetry.h
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "peregrine/utils/Preprocessors.h"

#include <algorithm>
#include <limits>

namespace pgn
{

    PGN_INLINE constexpr StackTelemetry::StackTelemetry(const size_t size) noexcept
        : _minMemoryUsage(std::numeric_limits<size_t>::max()),
          _minPaddingUsage(std::numeric_limits<size_t>::max()),
          _size(size)
    {}


    PGN_INLINE constexpr void StackTelemetry::incStackUsage(const size_t size, const size_t padding) noexcept
    {
        _currentUsage += size;
        updateMinMemoryUsage(size);
        updatePeakMemoryUsage(size);

        _totalPadding += padding;
        updateMinPaddingUsage(padding);
        updatePeakPaddingUsage(padding);
    }

    PGN_INLINE constexpr void StackTelemetry::decStackUsage(const size_t size, const size_t padding) noexcept
    {
        _currentUsage -= size;
        _totalPadding -= padding;
    }

    PGN_INLINE constexpr void StackTelemetry::updateMinMemoryUsage(const size_t usage) noexcept
    { _minMemoryUsage = std::min(_minMemoryUsage, usage); }


    PGN_INLINE constexpr void StackTelemetry::updatePeakMemoryUsage(const size_t usage) noexcept
    { _peakMemoryUsage = std::max(_peakMemoryUsage, usage); }


    PGN_INLINE constexpr void StackTelemetry::updateMinPaddingUsage(const size_t usage) noexcept
    { _minPaddingUsage = std::min(_minPaddingUsage, usage); }


    PGN_INLINE constexpr void StackTelemetry::updatePeakPaddingUsage(const size_t usage) noexcept
    { _peakPaddingUsage = std::max(_peakPaddingUsage, usage); }


    PGN_INLINE constexpr void StackTelemetry::resetCurrentUsage() noexcept
    {
        _currentUsage = 0;
        _totalPadding = 0;
    }


    PGN_INLINE constexpr void StackTelemetry::resetTelemetry() noexcept
    {
        _currentUsage    = 0;
        _minMemoryUsage  = std::numeric_limits<size_t>::max();
        _peakMemoryUsage = 0;

        _totalPadding     = 0;
        _minPaddingUsage  = std::numeric_limits<size_t>::max();
        _peakPaddingUsage = 0;
    }



    /**************************************
     *              GETTERS               *
     **************************************/

    PGN_INLINE constexpr size_t StackTelemetry::getStackSize() const noexcept { return _size; }

    PGN_INLINE constexpr size_t StackTelemetry::getCurrentMemoryUsage() const noexcept { return _currentUsage; }

    PGN_INLINE constexpr size_t StackTelemetry::getMinMemoryUsage() const noexcept { return _minMemoryUsage; }

    PGN_INLINE constexpr size_t StackTelemetry::getPeakMemoryUsage() const noexcept { return _peakMemoryUsage; }

    PGN_INLINE constexpr size_t StackTelemetry::getCurrentPadding() const noexcept { return _totalPadding; }

    PGN_INLINE constexpr size_t StackTelemetry::getPeakPadding() const noexcept { return _peakPaddingUsage; }

    PGN_INLINE constexpr size_t StackTelemetry::getMinPadding() const noexcept { return _minPaddingUsage; }

    PGN_INLINE constexpr size_t StackTelemetry::getTotalUsage() const noexcept { return _totalPadding + _currentUsage; }

} // namespace pgn
