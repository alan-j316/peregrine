#pragma once
/**
 * @file TLSFTestSetup.h
 * @author Alan Abraham P Kochumon
 * @date Created on: September 07, 2026
 *
 * @brief Contains all test fixtures used by all TLSF allocator tests.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "Mocks.h"
#include "Utils.h"

#include <gtest/gtest.h>
#include <peregrine/core/Constants.h>
#include <peregrine/memory/allocators/TLSF.h>


using namespace pgn::constants;

/**
 * @brief Test fixture for internally memory managed @ref pgn::TLSF.
 */
class InternallyManagedTLSFTests: public testing::Test
{
public:
    static constexpr size_t tlsfSize{ 2_MB };
    pgn::TLSF<pgn::MemPolicy::Internal> tlsf{ tlsfSize };
    using Header   = pgn::TLSF<pgn::MemPolicy::Internal>::Header;
    using Offset_t = pgn::TLSF<pgn::MemPolicy::Internal>::HeaderOffsetType;
};


/**
 * @brief Test fixture for externally memory managed @ref pgn::TLSF.
 */
class ExternallyManagedTLSFTests: public testing::Test
{
public:
    static constexpr size_t tlsfSize{ 2_MB };
    uint8_t* buffer = new uint8_t[tlsfSize]();
    pgn::TLSF<pgn::MemPolicy::External> tlsf{ buffer, tlsfSize };
    using Header   = pgn::TLSF<pgn::MemPolicy::External>::Header;
    using Offset_t = pgn::TLSF<pgn::MemPolicy::External>::HeaderOffsetType;

protected:
    ~ExternallyManagedTLSFTests() override { delete[] buffer; }
};
