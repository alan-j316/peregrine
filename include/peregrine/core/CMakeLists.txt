set(PEREGRINE_CORE_TARGET ${CMAKE_PROJECT_NAME}_Core)

add_library(
        ${PEREGRINE_CORE_TARGET} INTERFACE
        Bit.h
        Constants.h
        Helpers.h
        Helpers.tpp
        Multithreading.h
        Preprocessors.h
        Core.h
)
add_library(${PEREGRINE_LIB_NAME}::Core ALIAS ${PEREGRINE_CORE_TARGET})

target_compile_features(${PEREGRINE_CORE_TARGET} INTERFACE cxx_std_20)
set_target_properties(${PEREGRINE_CORE_TARGET} PROPERTIES LINKER_LANGUAGE CXX)

target_include_directories(
        ${PEREGRINE_CORE_TARGET} INTERFACE
        $<BUILD_INTERFACE:${PEREGRINE_LIB_ROOT_DIR}>
        $<INSTALL_INTERFACE:include>
)
