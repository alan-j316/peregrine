set(PEREGRINE_ALLOCATOR_TARGET "${CMAKE_PROJECT_NAME}_Memory_Allocators")

add_library(
        ${PEREGRINE_ALLOCATOR_TARGET} INTERFACE
        Arena.h
        Arena.tpp
        Stack.h
        Stack.tpp
        Policy.h
        TempArena.h
        TempArena.tpp
        Pool.h
        Pool.tpp
        TLSF.h
        TLSF.tpp
)
add_library(${PEREGRINE_LIB_NAME}::Memory::Allocators ALIAS ${PEREGRINE_ALLOCATOR_TARGET})

target_compile_features(${PEREGRINE_ALLOCATOR_TARGET} INTERFACE cxx_std_20)
set_target_properties(${PEREGRINE_ALLOCATOR_TARGET} PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(${PEREGRINE_ALLOCATOR_TARGET} INTERFACE ${PEREGRINE_LIB_ROOT_DIR})

target_link_libraries(${PEREGRINE_ALLOCATOR_TARGET} INTERFACE
        ${CMAKE_PROJECT_NAME}-StrictWarnings
        ${CMAKE_PROJECT_NAME}::Core
        ${CMAKE_PROJECT_NAME}::Platform
)
