/**
 * @file DeathTests.cpp
 * @author Alan Abraham P Kochumon
 * @date Created on: November 12, 2026
 *
 * @brief Validates memory managers assertions.
 *
 * @copyright Copyright (c) 2026 Alan Abraham P Kochumon
 */


#ifdef ENABLE_PMM_DEATH_TESTS

    #include <gtest/gtest.h>
    #include <peregrine/Peregrine.h>

namespace
{
    using namespace pmm::constants;
    class InternalMemoryManagerDeathTests: public testing::Test
    {
    public:
        static constexpr size_t SIZE = 50_MB;
        pmm::MemoryManager<> manager{ SIZE };
    };

    class ExternalMemoryManagerDeathTests: public testing::Test
    {
    public:
        static constexpr size_t SIZE = 50_MB;
        uint8_t* managerBuffer       = new uint8_t[SIZE];
        pmm::MemoryManager<pmm::TelPolicy::Enabled, pmm::MemPolicy::External> manager{ managerBuffer, SIZE };

        ~ExternalMemoryManagerDeathTests() override { delete[] managerBuffer; }
    };

} // namespace



/// +--------------------------------------------------------------------------------------------------+
/// |                               INTERNAL MEMORY MANAGED TESTS                                      |
/// +--------------------------------------------------------------------------------------------------+

/// +---------------------------------------------------------------------------------------+
/// |                               ARENA TESTS                                             |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerDeathTests, CreateArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createLocalArena(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingALocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingALocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, CreateSafeLocalArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeLocalArena(51_MB)), ""); }

TEST_F(InternalMemoryManagerDeathTests, ResizingASafeLocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingASafeLocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}

TEST_F(InternalMemoryManagerDeathTests, CreateMTArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createMTArena(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingAMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingAMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, CreateSafeMTArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeMTArena(51_MB)), ""); }



TEST_F(InternalMemoryManagerDeathTests, ResizingASafeMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingASafeMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}



/// +---------------------------------------------------------------------------------------+
/// |                                  STACK TESTS                                          |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerDeathTests, CreateStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createLocalStack(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingALocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingALocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, CreateSafeLocalStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeLocalStack(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingASafeLocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingASafeLocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, CreateMTStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createMTStack(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingAMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingAMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, CreateSafeMTStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeMTStack(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingASafeMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingASafeMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


/// +---------------------------------------------------------------------------------------+
/// |                                  POOL TESTS                                           |
/// +---------------------------------------------------------------------------------------+
// TODO:
//  TEST_F(InternalMemoryManagerDeathTests, CreatePool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize)
//  { EXPECT_DEATH(static_cast<void>(manager.createLocalPool(51, 1_MB)), ""); }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, ResizingALocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::LocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, FreeingALocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::LocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(InternalMemoryManagerDeathTests,
//  CreateSafeLocalPool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize) {
//  EXPECT_DEATH(static_cast<void>(manager.createSafeLocalPool(51, 1_MB)), ""); }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, ResizingASafeLocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeLocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, FreeingASafeLocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeLocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, CreateMTPool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize)
//  { EXPECT_DEATH(static_cast<void>(manager.createMTPool(51, 1_MB)), ""); }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, ResizingAMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::MTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, FreeingAMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::MTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, CreateSafeMTPool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize)
//  { EXPECT_DEATH(static_cast<void>(manager.createSafeMTPool(51, 1_MB)), ""); }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, ResizingASafeMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeMTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(InternalMemoryManagerDeathTests, FreeingASafeMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeMTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }


/// +---------------------------------------------------------------------------------------+
/// |                                   TLSF TESTS                                          |
/// +---------------------------------------------------------------------------------------+

TEST_F(InternalMemoryManagerDeathTests, CreateTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createLocalTLSF(51_MB)), ""); }

TEST_F(InternalMemoryManagerDeathTests, ResizingALocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingALocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}

TEST_F(InternalMemoryManagerDeathTests, CreateSafeLocalTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeLocalTLSF(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingASafeLocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingASafeLocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, CreateMTTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createMTTLSF(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingAMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingAMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}

TEST_F(InternalMemoryManagerDeathTests, CreateSafeMTTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeMTTLSF(51_MB)), ""); }


TEST_F(InternalMemoryManagerDeathTests, ResizingASafeMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(InternalMemoryManagerDeathTests, FreeingASafeMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}



/// +--------------------------------------------------------------------------------------------------+
/// |                               INTERNAL MEMORY MANAGED TESTS                                      |
/// +--------------------------------------------------------------------------------------------------+

/// +---------------------------------------------------------------------------------------+
/// |                               ARENA TESTS                                             |
/// +---------------------------------------------------------------------------------------+

TEST_F(ExternalMemoryManagerDeathTests, CreateArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createLocalArena(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingALocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingALocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, CreateSafeLocalArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeLocalArena(51_MB)), ""); }

TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeLocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeLocalArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}

TEST_F(ExternalMemoryManagerDeathTests, CreateMTArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createMTArena(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingAMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingAMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, CreateSafeMTArena_TriggersAssertion_WhenCreatingAnArenaLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeMTArena(51_MB)), ""); }



TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeMTArena_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTArena<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}



/// +---------------------------------------------------------------------------------------+
/// |                                  STACK TESTS                                          |
/// +---------------------------------------------------------------------------------------+

TEST_F(ExternalMemoryManagerDeathTests, CreateStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createLocalStack(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingALocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingALocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, CreateSafeLocalStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeLocalStack(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeLocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeLocalStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, CreateMTStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createMTStack(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingAMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingAMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, CreateSafeMTStack_TriggersAssertion_WhenCreatingAnStackLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeMTStack(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeMTStack_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTStack<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


/// +---------------------------------------------------------------------------------------+
/// |                                  POOL TESTS                                           |
/// +---------------------------------------------------------------------------------------+
// TODO:
//  TEST_F(ExternalMemoryManagerDeathTests, CreatePool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize)
//  { EXPECT_DEATH(static_cast<void>(manager.createLocalPool(51, 1_MB)), ""); }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, ResizingALocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::LocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, FreeingALocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::LocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests,
//  CreateSafeLocalPool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize) {
//  EXPECT_DEATH(static_cast<void>(manager.createSafeLocalPool(51, 1_MB)), ""); }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeLocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeLocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeLocalPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeLocalPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, CreateMTPool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize)
//  { EXPECT_DEATH(static_cast<void>(manager.createMTPool(51, 1_MB)), ""); }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, ResizingAMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::MTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, FreeingAMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::MTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, CreateSafeMTPool_TriggersAssertion_WhenCreatingAnPoolLargerThanMemorySize)
//  { EXPECT_DEATH(static_cast<void>(manager.createSafeMTPool(51, 1_MB)), ""); }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeMTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");
//
//      delete[] mem;
//  }
//
//
//  TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeMTPool_CreatedOutsideTheManager_TriggersAssertion)
//  {
//      constexpr auto size{ 1_MB };
//
//      const auto mem = new uint8_t[size];
//      pmm::SafeMTPool<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size, 1_KB, 128);
//      EXPECT_DEATH(manager.free(extAllocator), "");
//
//      delete[] mem;
//  }


/// +---------------------------------------------------------------------------------------+
/// |                                   TLSF TESTS                                          |
/// +---------------------------------------------------------------------------------------+

TEST_F(ExternalMemoryManagerDeathTests, CreateTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createLocalTLSF(51_MB)), ""); }

TEST_F(ExternalMemoryManagerDeathTests, ResizingALocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingALocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::LocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}

TEST_F(ExternalMemoryManagerDeathTests, CreateSafeLocalTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeLocalTLSF(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeLocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeLocalTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeLocalTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, CreateMTTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createMTTLSF(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingAMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingAMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::MTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, CreateSafeMTTLSF_TriggersAssertion_WhenCreatingAnTLSFLargerThanMemorySize)
{ EXPECT_DEATH(static_cast<void>(manager.createSafeMTTLSF(51_MB)), ""); }


TEST_F(ExternalMemoryManagerDeathTests, ResizingASafeMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.resize(extAllocator, 2_MB), "");

    delete[] mem;
}


TEST_F(ExternalMemoryManagerDeathTests, FreeingASafeMTTLSF_CreatedOutsideTheManager_TriggersAssertion)
{
    constexpr auto size{ 1_MB };

    const auto mem = new uint8_t[size];
    pmm::SafeMTTLSF<pmm::MemPolicy::External, pmm::TelPolicy::Enabled> extAllocator(mem, size);
    EXPECT_DEATH(manager.free(extAllocator), "");

    delete[] mem;
}

#endif
