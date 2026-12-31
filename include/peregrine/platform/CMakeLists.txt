set(PEREGRINE_PLATFORM_TARGET ${CMAKE_PROJECT_NAME}_Platform)

add_library(${PEREGRINE_PLATFORM_TARGET} STATIC Memory.h)
add_library(${CMAKE_PROJECT_NAME}::Platform ALIAS ${PEREGRINE_PLATFORM_TARGET})

target_compile_features(${PEREGRINE_PLATFORM_TARGET} PUBLIC cxx_std_20)
set_target_properties(${PEREGRINE_PLATFORM_TARGET} PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(${PEREGRINE_PLATFORM_TARGET} PUBLIC ${PEREGRINE_LIB_ROOT_DIR})

if (PEREGRINE_CURRENT_PLATFORM STREQUAL "Windows")
    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES WinMemory.cpp)
    add_compile_definitions(PEREGRINE_PLATFORM_WINDOWS=1)
    message(STATUS "[Peregrine]: Configuring memory exclusively for Windows.")
elseif (PEREGRINE_CURRENT_PLATFORM STREQUAL "Linux")
    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES LinuxMemory.cpp)
    add_compile_definitions(PEREGRINE_PLATFORM_LINUX=1)
    message(STATUS "[Peregrine]: Configuring memory exclusively for Linux.")
elseif (PEREGRINE_CURRENT_PLATFORM STREQUAL "Darwin")
    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES MacMemory.cpp)
    add_compile_definitions(PEREGRINE_PLATFORM_MACOS=1)
    message(STATUS "[Peregrine]: Configuring memory exclusively for Linux.")
    # TODO: Add Platform Specific Support (Currently uses generic allocation)
elseif (PEREGRINE_CURRENT_PLATFORM STREQUAL "PS5")
    #        list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES PS5Memory.cpp)
    #        add_compile_definitions(PEREGRINE_PLATFORM_PLAYSTATION=1)
    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES GenericMemory.cpp)
    add_compile_definitions(PEREGRINE_PLATFORM_GENERIC=1)
    message(STATUS "[Peregrine]: Configuring exclusively for PS5.")
elseif (PEREGRINE_CURRENT_PLATFORM STREQUAL "Xbox")
    #    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES XboxMemory.cpp)
    #    add_compile_definitions(PEREGRINE_PLATFORM_XBOX=1)
    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES GenericMemory.cpp)
    add_compile_definitions(PEREGRINE_PLATFORM_GENERIC=1)
    message(STATUS "[Peregrine]: Configuring exclusively for Xbox.")
elseif (PEREGRINE_CURRENT_PLATFORM STREQUAL "Switch")
    #    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES SwitchMemory.cpp)
    #    add_compile_definitions(PEREGRINE_PLATFORM_SWITCH=1)
    list(APPEND PEREGRINE_PLATFORM_SOURCE_FILES GenericMemory.cpp)
    add_compile_definitions(PEREGRINE_PLATFORM_GENERIC=1)
    message(STATUS "[Peregrine]: Configuring exclusively for Switch.")
endif ()

target_include_directories(
        ${PEREGRINE_PLATFORM_TARGET} PUBLIC
        $<BUILD_INTERFACE:${PEREGRINE_LIB_ROOT_DIR}>
        $<INSTALL_INTERFACE:include>
)

target_sources(
        ${PEREGRINE_PLATFORM_TARGET} PRIVATE ${PEREGRINE_PLATFORM_SOURCE_FILES}
)
