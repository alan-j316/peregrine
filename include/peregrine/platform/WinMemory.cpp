/**
 * @file WinMemory.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: August 3, 2026
 *
 * @brief Implementation of memory management functions defined in Memory.h specific to Windows.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "Memory.h"

#include <peregrine/core/Preprocessors.h>

#ifdef PEREGRINE_PLATFORM_WINDOWS
    #ifndef WIN32_LEAN_AND_MEAN
        #define WIN32_LEAN_AND_MEAN
    #endif
    #ifndef NOMINMAX
        #define NOMINMAX // Prevent windows from hijacking min and max functions
    #endif
    #include <Windows.h>

namespace pgn
{

    void* memAlloc(const size_t byteSize) noexcept // NOLINT(bugprone-exception-escape)
    {
        PGN_ASSERT_MSG(byteSize > 0, "Cannot allocate 0 bytes!");
        return VirtualAlloc(nullptr, byteSize, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    }


    bool memFree(void* ptr, size_t) noexcept // NOLINT(bugprone-exception-escape)
    {
        if (ptr == nullptr)
        {
            return false;
        }
        // Windows requires a dwSize of 0 to free the entire memory block reserved with VirtualAlloc
        return VirtualFree(ptr, 0, MEM_RELEASE);
    }

    MemoryDetails queryMemoryDetails() noexcept
    {
        SYSTEM_INFO info{};
        GetSystemInfo(&info);

        return MemoryDetails{ .pageSize = info.dwPageSize, .granularity = info.dwAllocationGranularity };
    }


} // namespace pgn

#endif
