message(STATUS "[Peregrine]: Unit Tests Enabled(PEREGRINE_TESTS).")
add_executable(PeregrineMemoryTests)
add_executable(PeregrineMemoryDeathTests)

add_subdirectory(allocators)
add_subdirectory(core)
add_subdirectory(telemetry)

target_link_libraries(
        PeregrineMemoryTests PRIVATE

        # Intermediates
        PeregrineMemoryAllocatorTests
        PeregrineMemoryCoreTests
        PeregrineMemoryTelemetryTests

        # Setup
        PeregrineTestSetup
)


target_link_libraries(
        PeregrineMemoryDeathTests PRIVATE

        # Intermediates
        PeregrineMemoryAllocatorDeathTests
        PeregrineMemoryCoreDeathTests

        # Setup
        PeregrineTestSetup
)

gtest_discover_tests(PeregrineMemoryTests)
gtest_discover_tests(PeregrineMemoryDeathTests)

set_target_properties(
        PeregrineMemoryAllocatorTests
        PeregrineMemoryCoreTests
        PeregrineMemoryTelemetryTests
        PeregrineMemoryAllocatorDeathTests
        PeregrineMemoryCoreDeathTests
        PROPERTIES FOLDER "Test Intermediates/"
)