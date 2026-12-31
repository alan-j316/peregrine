cmake_minimum_required(VERSION 3.28)
project(Peregrine LANGUAGES CXX)
enable_testing()

add_library(${PROJECT_NAME}-StrictWarnings INTERFACE) # Used for linking Warning flags
add_library(${PROJECT_NAME}-ASan INTERFACE) # Used for linking ASan

# Turn on solution folders
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(DevToolsDir "Dev Tools")

option(PGN_ASAN "Enable ASan" OFF) # Option to enable ASAN
option(PGN_STRICT_MODE "Enable Strict Warnings" OFF) # Option to enable compiler specific "Warning as Error"

option(PGN_DOCS "Enables Peregrine Doxygen Generation")
option(PGN_BENCHMARK "Enables Peregrine Benchmarks")
option(PGN_TESTS "Enables Peregrine Tests")

if (PGN_ASAN)
    include(cmake/ASan.cmake)
endif ()

if (PGN_STRICT_MODE)
    include(cmake/StrictMode.cmake)
endif ()

if (PGN_DOCS)
    include(cmake/Doxygen.cmake)
endif ()
# Platform is auto-detected
include(cmake/Platform.cmake)

# Interprocedural Optimization
include(CheckIPOSupported)
check_ipo_supported(RESULT IPO_SUPPORTED)
if (IPO_SUPPORTED)
    message(STATUS "Enabling Interprocedural Optimization")
    set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ${IPO_SUPPORTED})
endif ()


include(cmake/ClangFormat.cmake)
include(cmake/ClangTidy.cmake)
include(cmake/Dependencies.cmake)


# Multi-processor compilation
if (MSVC AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "Enabling Multiprocessor compilation on MSVC")
    add_compile_options("/MP")
endif ()

# Core Library
add_subdirectory(include)

if (PGN_TESTS)
    message(STATUS "Tests are enabled")
    add_subdirectory(tests)
endif ()

if (PGN_BENCHMARK)
    message(STATUS "Benchmarks are enabled")
    add_subdirectory(benchmarks)
endif ()

