add_library(
        PeregrineMemoryTelemetryTests OBJECT
)

target_sources(
        PeregrineMemoryTelemetryTests PRIVATE
        ArenaTelemetryTests.cpp
        StackTelemetryTests.cpp
        PoolTelemetryTests.cpp
        TLSFTelemetryTests.cpp
)

target_include_directories(
        PeregrineMemoryTelemetryTests PRIVATE
        ${PEREGRINE_TEST_ROOT_DIR}/include
)

target_link_libraries(
        PeregrineMemoryTelemetryTests PRIVATE
        PeregrineTestSetup
        Peregrine::Memory
)