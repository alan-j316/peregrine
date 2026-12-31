include(GoogleTest)
message(STATUS "[Peregrine]: Unit Tests Enabled(PEREGRINE_TESTS).")

set(PEREGRINE_TEST_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_library(PeregrineTestSetup INTERFACE
        include/Mocks.h
        include/Types.h
        include/Utils.h
)

target_link_libraries(
        PeregrineTestSetup
        INTERFACE
        GTest::gtest_main
        ${CMAKE_PROJECT_NAME}-StrictWarnings
)

# Enable death tests only in debug mode
target_compile_definitions(PeregrineTestSetup INTERFACE
        $<$<CONFIG:Debug>:ENABLE_PEREGRINE_DEATH_TESTS>
)

# Enables GTest's Friend tests
# Unless the consuming application has GTest imported, DON'T enable this!!
target_compile_definitions(PeregrineTestSetup INTERFACE ENABLE_PEREGRINE_TESTS ENABLE_PEREGRINE_TELEMETRY)

target_include_directories(
        PeregrineTestSetup INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

add_subdirectory(peregrine/containers)
add_subdirectory(peregrine/core)
add_subdirectory(peregrine/memory)
add_subdirectory(peregrine/platform)
