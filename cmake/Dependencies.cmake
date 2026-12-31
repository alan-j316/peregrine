include_guard()
include(FetchContent)

set(VENDORS_DIR "Vendors")

FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG 52eb8108c5bdec04579160ae17225d66034bd723 # release-1.17.0
        SYSTEM
)

FetchContent_Declare(
        google_benchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG v1.9.5
        SYSTEM
)

set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE) # Disables google benchmark from creating its own test suite

if (PEREGRINE_TESTS)
    FetchContent_MakeAvailable(googletest)
    set_target_properties(gtest gtest_main gmock gmock_main PROPERTIES FOLDER "Vendors/Google/GTest")
endif ()

if (PEREGRINE_BENCHMARK)
    FetchContent_MakeAvailable(google_benchmark)
    set_target_properties(benchmark benchmark_main PROPERTIES FOLDER "Vendors/Google/Benchmark")
endif ()