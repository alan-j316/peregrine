# ------------------------------------------------------------------------------------
# NORMAL TESTS
# ------------------------------------------------------------------------------------
add_library(PeregrineMemoryAllocatorTests OBJECT)

target_sources(
        PeregrineMemoryAllocatorTests
        PRIVATE

        arena/ManagedArenaTests.cpp
        arena/UnmanagedArenaTests.cpp
        arena/SafeArenaTests.cpp
        arena/MultithreadingTests.cpp

        stack/LooseStackTests.cpp
        stack/StrictStackTests.cpp
        stack/StackMemoryManagementTests.cpp
        stack/TelemetryIntegrationTests.cpp
        stack/SafeStackTests.cpp
        stack/MultithreadingTests.cpp

        pool/AllocatorTests.cpp
        pool/TelemetryIntegrationTests.cpp
        pool/SafePoolTests.cpp
        pool/MultithreadingTests.cpp

        tlsf/HeaderTests.cpp
        tlsf/InternallyManagedTLSFTests.cpp
        tlsf/InternallyManagedTLSFTelemetryIntegrationTests.cpp
        tlsf/ExternallyManagedTLSFTests.cpp
        tlsf/ExternallyManagedTLSFTelemetryIntegrationTests.cpp
        tlsf/SafeModeTests.cpp
        tlsf/MultithreadingTests.cpp

        TempArenaTests.cpp

        # Headers
        pool/PoolTestSetup.h
        stack/StackTestSetup.h
        tlsf/TLSFTestSetup.h
)

# Disable padded warning for Mock.h
target_compile_options(PeregrineMemoryAllocatorTests PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/wd4324>)

target_include_directories(
        PeregrineMemoryAllocatorTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrineMemoryAllocatorTests PRIVATE
        PeregrineTestSetup
        Peregrine::Memory
)


# ------------------------------------------------------------------------------------
# DEATH TESTS
# ------------------------------------------------------------------------------------
add_library(PeregrineMemoryAllocatorDeathTests OBJECT)

target_sources(
        PeregrineMemoryAllocatorDeathTests
        PRIVATE
        pool/DeathTests.cpp
        stack/DeathTests.cpp
        arena/DeathTests.cpp
        tlsf/DeathTests.cpp
)

target_include_directories(
        PeregrineMemoryAllocatorDeathTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrineMemoryAllocatorDeathTests PRIVATE
        PeregrineTestSetup
        Peregrine::Memory
)