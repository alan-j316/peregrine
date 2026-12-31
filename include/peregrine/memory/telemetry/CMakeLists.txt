set(PEREGRINE_TELEMETRY_TARGET "${CMAKE_PROJECT_NAME}_Memory_Telemetry")

add_library(
        ${PEREGRINE_TELEMETRY_TARGET} INTERFACE
        ArenaTelemetry.h
        ArenaTelemetry.tpp
        StackTelemetry.h
        StackTelemetry.tpp
        PoolTelemetry.h
        PoolTelemetry.tpp
        TLSFTelemetry.h
        TLSFTelemetry.tpp
)
add_library(${PEREGRINE_LIB_NAME}::Memory::Telemetry ALIAS ${PEREGRINE_TELEMETRY_TARGET})

target_compile_features(${PEREGRINE_TELEMETRY_TARGET} INTERFACE cxx_std_20)
set_target_properties(${PEREGRINE_TELEMETRY_TARGET} PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(${PEREGRINE_TELEMETRY_TARGET} INTERFACE ${PEREGRINE_LIB_ROOT_DIR})

target_link_libraries(${PEREGRINE_TELEMETRY_TARGET} INTERFACE
        ${CMAKE_PROJECT_NAME}-StrictWarnings
        ${CMAKE_PROJECT_NAME}::Core
        ${CMAKE_PROJECT_NAME}::Platform
)
