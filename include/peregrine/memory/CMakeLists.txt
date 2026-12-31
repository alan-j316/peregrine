set(PEREGRINE_MEMORY_TARGET ${CMAKE_PROJECT_NAME}_Memory)

add_library(${PEREGRINE_MEMORY_TARGET} INTERFACE Memory.h)
add_library(${CMAKE_PROJECT_NAME}::Memory ALIAS ${PEREGRINE_MEMORY_TARGET})

set_target_properties(${PEREGRINE_MEMORY_TARGET} PROPERTIES LINKER_LANGUAGE CXX)
target_compile_features(${PEREGRINE_MEMORY_TARGET} INTERFACE cxx_std_20)
set_target_properties(${PEREGRINE_MEMORY_TARGET} PROPERTIES INTERFACE_CXX_EXTENSIONS OFF)

add_subdirectory(allocators)
add_subdirectory(core)
add_subdirectory(telemetry)

target_include_directories(
        ${PEREGRINE_MEMORY_TARGET} INTERFACE
        $<BUILD_INTERFACE:${PEREGRINE_LIB_ROOT_DIR}>
        $<INSTALL_INTERFACE:include>
)

target_link_libraries(
        ${PEREGRINE_MEMORY_TARGET} INTERFACE
        ${CMAKE_PROJECT_NAME}-StrictWarnings
        ${CMAKE_PROJECT_NAME}::Memory::Allocators
        ${CMAKE_PROJECT_NAME}::Memory::Telemetry
        ${CMAKE_PROJECT_NAME}::Memory::Core
        ${CMAKE_PROJECT_NAME}::Core
        ${CMAKE_PROJECT_NAME}::Platform
)
