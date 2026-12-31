# ------------------------------------------------------------------------------------
# NORMAL TESTS
# ------------------------------------------------------------------------------------
add_executable(PeregrineContainersTests)

target_sources(
        PeregrineContainersTests
        PRIVATE
        PoolRegistry.cpp
)

# Disable padded warning for Mock.h
target_compile_options(PeregrineContainersTests PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/wd4324>)

target_include_directories(
        PeregrineContainersTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrineContainersTests PRIVATE
        PeregrineTestSetup
        Peregrine::Memory
)


# ------------------------------------------------------------------------------------
# DEATH TESTS
# ------------------------------------------------------------------------------------
#add_executable(PeregrineContainersDeathTests)
#
#target_sources(
#        PeregrineContainersDeathTests
#        PRIVATE
#        DeathTests.cpp
#)
#
#target_include_directories(
#        PeregrineContainersDeathTests PRIVATE
#        ${PEREGRINE_TEST_ROOT_DIR}/include
#)
#
#target_link_libraries(
#        PeregrineContainersDeathTests PRIVATE
#        PeregrineTestSetup
#        Peregrine::Containers
#)
#
#gtest_discover_tests(PeregrineContainersTests)
#gtest_discover_tests(PeregrineContainersDeathTests)