add_library(
        PeregrineCoreTests OBJECT
        BitTests.cpp
        ConstantTests.cpp
        HelpersTest.cpp
        MultithreadingTests.cpp
)

target_compile_features(PeregrineCoreTests PUBLIC cxx_std_20)

target_include_directories(
        PeregrineCoreTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrineCoreTests PRIVATE
        PeregrineTestSetup
        Peregrine::Core
)