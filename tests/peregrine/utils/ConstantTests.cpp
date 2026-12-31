/**
 * @file ConstantTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: July 28, 2026
 *
 * @brief Verifies size constants provided by Peregrine.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include <Utils.h>
#include <cstdint>
#include <gtest/gtest.h>
#include <peregrine/utils/Constants.h>




/** Verify that the @ref pgn::constant primitives are initialized to the correct size. */
namespace
{
    using namespace pgn::constants;
    static_assert(BYTE == 1);
    static_assert(WORD == 2);
    static_assert(DWORD == 4);
    static_assert(QWORD == 8);
    static_assert(KB == 1024);
    static_assert(MB == 1048576);
    static_assert(GB == 1073741824);
    static_assert(TB == 1099511627776);

    // User defined literals
    static_assert(5_B == 5);
    static_assert(10_KB == 10240);
    static_assert(10_MB == 10485760);
    static_assert(10_GB == 10737418240);
    static_assert(10_TB == 10995116277760);
} // namespace


/** @brief Verify that _B user-defined literal prefix returns calling value. */
TEST(UserDefinedLiteralTest, BReturnsSameByteValue) { EXPECT_EQ(316, 316_B); }


/** @brief Verify that _KB user-defined literal prefix returns calling value times 1024. */
TEST(UserDefinedLiteralTest, KBReturnsKilobyteValueInBytes) { EXPECT_EQ(323584, 316_KB); }


/** @brief Verify that _MB user-defined literal prefix returns calling value times 1048576. */
TEST(UserDefinedLiteralTest, MBReturnsMegabyteValueInBytes) { EXPECT_EQ(331350016, 316_MB); }


/** @brief Verify that _GB user-defined literal prefix returns calling value times 1073741824. */
TEST(UserDefinedLiteralTest, GBReturnsGigabyteValueInBytes) { EXPECT_EQ(339302416384, 316_GB); }


/** @brief Verify that _TB user-defined literal prefix returns calling value times 1099511627776. */
TEST(UserDefinedLiteralTest, TBReturnsGigabyteValueInBytes) { EXPECT_EQ(347445674377216, 316_TB); }


