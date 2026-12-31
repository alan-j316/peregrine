/**
 * @file LinuxMemory.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: August 3, 2026
 *
 * @brief Platform-agnostic implementation of memory managemenet functions defined in Memory.h.
 *        It is recommended to use platform specific variants whenever possible.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "Memory.h"

#include <peregrine/core/Preprocessors.h>


#ifdef PEREGRINE_PLATFORM_GENERIC

    #include <cstdlib>
    #include <cstring>

namespace pgn
{
    void* memAlloc(const size_t byteSize) noexcept // NOLINT(bugprone-exception-escape)
    {
        PGN_ASSERT_MSG(byteSize > 0, "Cannot allocate 0 bytes!");
        auto buffer = std::malloc(byteSize);
        return memset(buffer, 0, byteSize);
    }


    bool memFree(void* start, size_t) noexcept // NOLINT(bugprone-exception-escape)
    {
        if (start == nullptr || size == 0)
        {
            return false;
        }
        std::free(start);
        return true;
    }

    MemoryDetails queryMemoryDetails() noexcept
    { // This function returns a dummy 4KB for page size and granularity.
        return MemoryDetails{ .pageSize = 4096, .granularity = 4096 };
    }

} // namespace pgn

#endif
