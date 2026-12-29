#pragma once
/**
 * @file MemoryManagerTestSetup.h
 * @author Alan Abraham P Kochumon
 * @date Created on: December 29, 2026
 *
 * @brief Test setup for memory manager.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */

#include <gtest/gtest.h>
#include <peregrine/Peregrine.h>

using namespace pmm::constants;

class InternalMemoryManagerTests: public testing::Test
{
public:
    static constexpr size_t SIZE = 100_MB;
    pmm::MemoryManager<> manager{ SIZE };
};


class ExternalMemoryManagerTests: public testing::Test
{
public:
    static constexpr size_t SIZE = 100_MB;
    uint8_t* managerBuffer       = new uint8_t[SIZE];
    pmm::MemoryManager<pmm::TelPolicy::Enabled, pmm::MemPolicy::External> manager{ managerBuffer, SIZE };

    ~ExternalMemoryManagerTests() override { delete[] managerBuffer; }
};
