# ------------------------------------------------------------------------------------
# NORMAL TESTS
# ------------------------------------------------------------------------------------
add_library(PeregrineMemoryCoreTests OBJECT)

target_sources(
        PeregrineMemoryCoreTests
        PRIVATE
        AliasTests.cpp
        PoolRegistry.cpp

        memory-manager/MemoryManagerTestSetup.h
        memory-manager/InternalMemoryManagerTests.cpp
        memory-manager/ExternalMemoryManagerTests.cpp
        memory-manager/MultithreadedTests.cpp
)

# Disable padded warning for Mock.h
target_compile_options(PeregrineMemoryCoreTests PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/wd4324>)

target_include_directories(
        PeregrineMemoryCoreTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrineMemoryCoreTests PRIVATE
        PeregrineTestSetup
        Peregrine::Memory
)


# ------------------------------------------------------------------------------------
# DEATH TESTS
# ------------------------------------------------------------------------------------
add_library(PeregrineMemoryCoreDeathTests OBJECT)

target_sources(
        PeregrineMemoryCoreDeathTests
        PRIVATE
        memory-manager/DeathTests.cpp
)

target_include_directories(
        PeregrineMemoryCoreDeathTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrineMemoryCoreDeathTests PRIVATE
        PeregrineTestSetup
        Peregrine::Memory
)