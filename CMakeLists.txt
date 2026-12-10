# CORRUPT_01
# Native Desktop Build Configuration
# Hardware revision: REV_00

cmake_minimum_required(VERSION 3.20)

project(
    CORRUPT_01
    VERSION 0.0.1
    DESCRIPTION "Programmable Signal Destruction Engine"
    LANGUAGES CXX
)

# Native C++ configuration
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Desktop audio dependencies
find_package(PkgConfig REQUIRED)

pkg_check_modules(
    SNDFILE
    REQUIRED
    IMPORTED_TARGET
    sndfile
)

# Shared compiler warning configuration
function(corrupt_enable_warnings target)

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        target_compile_options(
            ${target}
            PRIVATE
                -Wall
                -Wextra
                -Werror
                -Wpedantic
        )
    endif()

endfunction()

# Portable DSP core
# Currently header-only.
add_library(corrupt_dsp INTERFACE)

target_include_directories(
    corrupt_dsp
    INTERFACE
        "${PROJECT_SOURCE_DIR}/dsp/include"
)

target_compile_features(
    corrupt_dsp
    INTERFACE
        cxx_std_17
)

# Native offline audio renderer
add_executable(
    corrupt-render
    laboratory/dsp/corrupt_render.cpp
)

target_link_libraries(
    corrupt-render
    PRIVATE
        corrupt_dsp
        PkgConfig::SNDFILE
)

corrupt_enable_warnings(corrupt-render)

# Native testing infrastructure
include(CTest)

if(BUILD_TESTING)

    add_executable(
        test_signal_processor
        tests/test_signal_processor.cpp
    )

    target_link_libraries(
        test_signal_processor
        PRIVATE
            corrupt_dsp
    )

    corrupt_enable_warnings(test_signal_processor)

    add_test(
        NAME dsp_signal_processor
        COMMAND test_signal_processor
    )

endif()
