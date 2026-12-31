/**
 * @file HelpersTest.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: July 29, 2026
 *
 * @brief Verifies peregrine's helper function logic.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#include "Mocks.h"

#include <gtest/gtest.h>
#include <peregrine/utils/Helpers.h>




namespace
{
    /**************************************
     *                                    *
     *             TEST SETUP             *
     *                                    *
     **************************************/

    /// @test Structure for grouping parameters for alignment padding calculation tests.
    struct AlignmentPaddingParams
    {
        size_t unAlignedSize{ 0 }, alignment{ 0 }, paddingRequired{ 0 };
    };
    /// @test Test fixture for alignment padding calculation.
    class AlignmentPaddingTests: public testing::TestWithParam<AlignmentPaddingParams>
    {};
    // NOLINT(modernize-use-cxx17-variable-templates)
    INSTANTIATE_TEST_SUITE_P(
        PowersOfTwoAlignment, AlignmentPaddingTests,
        testing::Values(AlignmentPaddingParams{ .unAlignedSize = 13, .alignment = 8, .paddingRequired = 3 },
                        AlignmentPaddingParams{ .unAlignedSize = 15, .alignment = 128, .paddingRequired = 113 },
                        AlignmentPaddingParams{ .unAlignedSize = 128, .alignment = 128, .paddingRequired = 0 },
                        AlignmentPaddingParams{ .unAlignedSize = 24, .alignment = 8, .paddingRequired = 0 }));


#ifndef NDEBUG
    class NonPowerOfTwoAlignmentTests: public testing::TestWithParam<size_t>
    {};
    // NOLINT(modernize-use-cxx17-variable-templates)
    INSTANTIATE_TEST_SUITE_P(InvalidAlignment, NonPowerOfTwoAlignmentTests, testing::Values(0, 3, 6, 127, 4092));
#endif


    /// @test Test fixture for alignment padding bad alignments.

} // namespace



TEST_P(AlignmentPaddingTests, ReturnsValidPadding)
{
    const auto& [unAlignedSize, alignment, padding] = GetParam();
    ASSERT_EQ(padding, pgn::calcAlignmentPadding(unAlignedSize, alignment));
}

#ifndef NDEBUG

TEST_P(NonPowerOfTwoAlignmentTests, NonPowerOfTwoAlignment_TriggersAssertion_InDebugMode)
{
    const auto alignment = GetParam();
    ASSERT_DEBUG_DEATH(pgn::calcAlignmentPadding(2049, alignment), "");
}

#endif


