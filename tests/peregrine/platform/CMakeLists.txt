# ------------------------------------------------------------------------------------
# NORMAL TESTS
# ------------------------------------------------------------------------------------
add_executable(
        PeregrinePlatformTests
        MemoryTests.cpp
)
target_compile_features(PeregrinePlatformTests PRIVATE cxx_std_20)

target_include_directories(
        PeregrinePlatformTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(
        PeregrinePlatformTests PRIVATE
        PeregrineTestSetup
        Peregrine::Platform
)


# ------------------------------------------------------------------------------------
# DEATH TESTS
# ------------------------------------------------------------------------------------
add_executable(
        PeregrinePlatformDeathTests
        death-tests/MemoryTests.cpp
)
target_compile_features(PeregrinePlatformDeathTests PRIVATE cxx_std_20)

target_include_directories(
        PeregrinePlatformDeathTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrinePlatformDeathTests PRIVATE
        PeregrineTestSetup
        Peregrine::Platform
)

gtest_discover_tests(PeregrinePlatformTests)
gtest_discover_tests(PeregrinePlatformDeathTests)