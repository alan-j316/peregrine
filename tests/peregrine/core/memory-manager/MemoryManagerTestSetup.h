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

#include <format>
#include <gtest/gtest.h>
#include <optional>
#include <peregrine/Peregrine.h>

using namespace pgn::constants;

class InternalMemoryManagerTests: public testing::Test
{
public:
    static constexpr size_t SIZE = 100_MB;
    pgn::MemoryManager<> manager{ SIZE };
};


class ExternalMemoryManagerTests: public testing::Test
{
public:
    static constexpr size_t SIZE = 100_MB;
    uint8_t* managerBuffer       = new uint8_t[SIZE];
    pgn::MemoryManager<pgn::TelPolicy::Enabled, pgn::MemPolicy::External> manager{ managerBuffer, SIZE };

    ~ExternalMemoryManagerTests() override { delete[] managerBuffer; }
};


namespace pgn::test
{

    // NOTE: All memory allocator created from memory manager uses external memory policy as
    //       they are use the manager's buffer.
    /// +---------------------------------------------------------------------------------------+
    /// |                            ARENA SPECIFICATION                                        |
    /// +---------------------------------------------------------------------------------------+
    struct LocalArenaSpec
    {
        using AllocatorType = LocalArena<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Local Arena"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createLocalArena(size); }
    };


    struct SafeLocalArenaSpec
    {
        using AllocatorType = SafeLocalArena<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Local Arena"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createSafeLocalArena(size); }
    };


    struct MTArenaSpec
    {
        using AllocatorType = MTArena<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Multi-thread Arena"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createMTArena(size); }
    };


    struct SafeMTArenaSpec
    {
        using AllocatorType = SafeMTArena<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Multi-thread Arena"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createSafeMTArena(size); }
    };


    /// +---------------------------------------------------------------------------------------+
    /// |                            STACK SPECIFICATION                                        |
    /// +---------------------------------------------------------------------------------------+
    struct LocalStackSpec
    {
        using AllocatorType = LocalStack<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Local Stack"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createLocalStack(size); }
    };


    struct SafeLocalStackSpec
    {
        using AllocatorType = SafeLocalStack<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Local Stack"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createSafeLocalStack(size); }
    };


    struct MTStackSpec
    {
        using AllocatorType = MTStack<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Multi-thread Stack"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createMTStack(size); }
    };


    struct SafeMTStackSpec
    {
        using AllocatorType = SafeMTStack<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Multi-thread Stack"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createSafeMTStack(size); }
    };


    /// +---------------------------------------------------------------------------------------+
    /// |                              TLSF SPECIFICATION                                       |
    /// +---------------------------------------------------------------------------------------+

    struct LocalTLSFSpec
    {
        using AllocatorType = LocalTLSF<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Local TLSF"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createLocalTLSF(size); }
    };


    struct SafeLocalTLSFSpec
    {
        using AllocatorType = SafeLocalTLSF<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Local TLSF"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createSafeLocalTLSF(size); }
    };


    struct MTTLSFSpec
    {
        using AllocatorType = MTTLSF<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Multi-thread TLSF"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createMTTLSF(size); }
    };


    struct SafeMTTLSFSpec
    {
        using AllocatorType = SafeMTTLSF<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Multi-thread TLSF"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t size) noexcept
        { return manager.createSafeMTTLSF(size); }
    };


    /// +---------------------------------------------------------------------------------------+
    /// |                              POOL SPECIFICATION                                       |
    /// +---------------------------------------------------------------------------------------+

    struct LocalPoolSpec
    {
        using AllocatorType = LocalPool<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Local Pool"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t count, const size_t blockSize,
                                     const size_t blockAlignment) noexcept
        { return manager.createLocalPool(count, blockSize, blockAlignment); }
    };


    struct SafeLocalPoolSpec
    {
        using AllocatorType = SafeLocalPool<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Local Pool"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t count, const size_t blockSize,
                                     const size_t blockAlignment) noexcept
        { return manager.createSafeLocalPool(count, blockSize, blockAlignment); }
    };


    struct MTPoolSpec
    {
        using AllocatorType = MTPool<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Multi-thread Pool"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t count, const size_t blockSize,
                                     const size_t blockAlignment) noexcept
        { return manager.createMTPool(count, blockSize, blockAlignment); }
    };


    struct SafeMTPoolSpec
    {
        using AllocatorType = SafeMTPool<MemPolicy::External, TelPolicy::Enabled>;
        static constexpr std::string_view name() { return "Safe Multi-thread Pool"; }

        template <typename Manager>
        static constexpr auto create(Manager& manager, const size_t count, const size_t blockSize,
                                     const size_t blockAlignment) noexcept
        { return manager.createSafeMTPool(count, blockSize, blockAlignment); }
    };



    /// +---------------------------------------------------------------------------------------+
    /// |                                  TEST MATRIX                                          |
    /// +---------------------------------------------------------------------------------------+

    template <typename AllocatorSpec, MemPolicy MemoryPolicy>
    struct AllocatorSpecTestMatrix
    {
        using AllocatorSpecType                     = AllocatorSpec;
        static constexpr auto CURRENT_MEMORY_POLICY = MemoryPolicy;
    };

    struct AllocatorSpecTestMatrixNameGenerator
    {
        template <typename TestMatrix>
        static std::string GetName(int) // NOLINT
        {
            std::string memoryType = "External";
            if (TestMatrix::CURRENT_MEMORY_POLICY == MemPolicy::Internal)
            {
                memoryType = "Internal";
            }
            return std::format("{}ly Managed Memory/{}", memoryType, TestMatrix::AllocatorSpecType::name());
        }
    };



    /// +---------------------------------------------------------------------------------------+
    /// |                                  GTEST TYPES                                          |
    /// +---------------------------------------------------------------------------------------+

    using MemoryManagerVariableSizeAllocatorTestMatrix = testing::Types<
        // Internal
        AllocatorSpecTestMatrix<LocalArenaSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeLocalArenaSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<MTArenaSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeMTArenaSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<LocalStackSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeLocalStackSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<MTStackSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeMTStackSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<LocalTLSFSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeLocalTLSFSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<MTTLSFSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeMTTLSFSpec, MemPolicy::Internal>,

        // External
        AllocatorSpecTestMatrix<LocalArenaSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeLocalArenaSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<MTArenaSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeMTArenaSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<LocalStackSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeLocalStackSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<MTStackSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeMTStackSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<LocalTLSFSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeLocalTLSFSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<MTTLSFSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeMTTLSFSpec, MemPolicy::External>>;

    using MemoryManagerBlockAllocatorTestMatrix = testing::Types<
        // Internal
        AllocatorSpecTestMatrix<LocalPoolSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeLocalPoolSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<MTPoolSpec, MemPolicy::Internal>,
        AllocatorSpecTestMatrix<SafeMTPoolSpec, MemPolicy::Internal>,

        // External
        AllocatorSpecTestMatrix<LocalPoolSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeLocalPoolSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<MTPoolSpec, MemPolicy::External>,
        AllocatorSpecTestMatrix<SafeMTPoolSpec, MemPolicy::External>>;

} // namespace pgn::test
