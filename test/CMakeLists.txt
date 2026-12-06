cmake_minimum_required(VERSION 3.10)

project(Sh4zamTest
        VERSION     ${SHZ_VERSION}
        DESCRIPTION "Unit tests for SH4ZAM"
        LANGUAGES   C CXX ASM)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

# A project that adds sh4zam after its own libGimbal or cglm (the Saturn's, sdk/tests/sh4zam in saturn-fullset,
# adds the libGimbal fork with the Saturn platform) keeps them; otherwise the submodules are used.
if(NOT TARGET libGimbal)
    add_subdirectory(libgimbal)
endif()

if(NOT TARGET cglm)
    set(CGLM_SHARED OFF)
    set(CGLM_STATIC ON)
    add_subdirectory(cglm)
endif()

if(PLATFORM_DREAMCAST)
    target_compile_options(cglm PRIVATE -fno-fast-math)
endif()

set(SHZ_TEST_SUITE_SOURCES
    shz_scalar_test_suite.cpp
    shz_trig_test_suite.cpp
    shz_vector_test_suite.cpp
    shz_quat_test_suite.cpp
    shz_xmtrx_test_suite.cpp
    shz_matrix_test_suite.cpp
    shz_mem_test_suite.cpp
    shz_complex_test_suite.cpp)

if(CMAKE_SYSTEM_PROCESSOR STREQUAL "sh2")
    # The Saturn (Janus): a program is a disc (saturn_add_disc, from the SDK the project adding this one added
    # first), and it lives in the 1 MB of high work RAM, which the suites don't fit in together: 1.8 MB of SH-2
    # code at -Os without the benchmarks, the matrix suite 600 KB alone (sh2eb-elf-size, 05-12-2026). So a disc
    # per suite, in the scenario's order (shz_test_scenario.c's SHZ_TESTS_ENQUEUE_), and the discs' reports one
    # after the other are the scenario's. SHZ_SATURN_DISC_OPTIONS and SHZ_SATURN_DISC_SOURCES are that project's.
    if(NOT COMMAND saturn_add_disc)
        message(FATAL_ERROR "sh2: add Janus's SDK (saturn.cmake) before sh4zam")
    endif()
    add_custom_target(Sh4zamTests_discs)
    set(place 0)
    foreach(suite IN LISTS SHZ_TEST_SUITE_SOURCES)
        set(disc Sh4zamTests_${place})
        saturn_add_disc(${disc}
            SOURCES shz_test.c shz_test_scenario.c ${SHZ_TEST_SUITE_SOURCES} ${SHZ_SATURN_DISC_SOURCES}
            ${SHZ_SATURN_DISC_OPTIONS})
        # The tests are C++23 (std::print, concepts); Janus gives a program -std=c++17 as its first own option,
        # and the last -std on the line is the one in effect.
        target_compile_options(${disc} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++23>)
        target_compile_definitions(${disc} PRIVATE SHZ_TEST_FIRST=${place} SHZ_TEST_LAST=${place})
        if(suite STREQUAL "shz_xmtrx_test_suite.cpp")
            # The XMTRX suite's disc overflows high work RAM at -O2, by 294,736 bytes (05-12-2026); at -Os the
            # suite's code is 600 KB instead of 964 KB. A program's own -O comes after Janus's and wins.
            target_compile_options(${disc} PRIVATE -Os)
            target_link_options(${disc} PRIVATE -Os)
        endif()
        target_include_directories(${disc} PRIVATE ..)
        target_link_libraries(${disc} PRIVATE libGimbal sh4zam cglm)
        if(SHZ_DISABLE_BENCHMARKS)
            target_compile_definitions(${disc} PRIVATE SHZ_DISABLE_BENCHMARKS)
        endif()
        add_dependencies(Sh4zamTests_discs ${disc}_disc)
        math(EXPR place "${place} + 1")
    endforeach()
    return()
endif()

add_executable(Sh4zamTests
    shz_test.c
    shz_test_scenario.c
    shz_test_scenario.h
    shz_test.hpp
    shz_complex_test_suite.cpp
    shz_scalar_test_suite.cpp
    shz_trig_test_suite.cpp
    shz_vector_test_suite.cpp
    shz_quat_test_suite.cpp
    shz_xmtrx_test_suite.cpp
    shz_matrix_test_suite.cpp
    shz_mem_test_suite.cpp)

target_include_directories(Sh4zamTests
    PRIVATE ..)

set(LIBS libGimbal sh4zam cglm)

if(PLATFORM_DREAMCAST)
    list(APPEND LIBS fastmem)
endif()

if(MINGW)
    list(APPEND LIBS stdc++exp)
endif()

target_link_libraries(Sh4zamTests PRIVATE ${LIBS})

if(PLATFORM_DREAMCAST)
    include(kallistios REQUIRED)
    kos_run_target(Sh4zamTests run-sh4zam-tests)
endif()

add_subdirectory(util)

option(SHZ_DISABLE_BENCHMARKS "Disable SH4ZAM test benchmarks" OFF)

if(SHZ_DISABLE_BENCHMARKS)
    target_compile_definitions(Sh4zamTests PRIVATE SHZ_DISABLE_BENCHMARKS)
endif(SHZ_DISABLE_BENCHMARKS)

