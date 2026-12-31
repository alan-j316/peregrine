set(PEREGRINE_CORE_TARGET "${CMAKE_PROJECT_NAME}_Memory_Core")

add_library(
        ${PEREGRINE_CORE_TARGET} INTERFACE
        Alias.h
        MemoryManager.h
        MemoryManager.tpp
)
add_library(${PEREGRINE_LIB_NAME}::Memory::Core ALIAS ${PEREGRINE_CORE_TARGET})

target_compile_features(${PEREGRINE_CORE_TARGET} INTERFACE cxx_std_20)
set_target_properties(${PEREGRINE_CORE_TARGET} PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(${PEREGRINE_CORE_TARGET} INTERFACE ${PEREGRINE_LIB_ROOT_DIR})

target_link_libraries(${PEREGRINE_CORE_TARGET} INTERFACE
        ${CMAKE_PROJECT_NAME}-StrictWarnings
        ${CMAKE_PROJECT_NAME}::Core
        ${CMAKE_PROJECT_NAME}::Platform
)
