cmake_minimum_required(VERSION 3.21)

# 0.x while the rewrite is in progress; becomes 2.0.0 when it replaces the Python engine
project(felis VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # -std=c++20, not -std=gnu++20
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # compile_commands.json, for clang-tidy

option(FELIS_BUILD_TESTS "Build the tests" ON)
option(FELIS_WARNINGS_AS_ERRORS "Treat compiler warnings as errors (CI turns this on)" OFF)

# warning flags, only for our own code (not GoogleTest)
add_library(felis_warnings INTERFACE)
if(MSVC)
    target_compile_options(felis_warnings INTERFACE /W4 /permissive-)
    if(FELIS_WARNINGS_AS_ERRORS)
        target_compile_options(felis_warnings INTERFACE /WX)
    endif()
else()
    target_compile_options(felis_warnings INTERFACE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
    if(FELIS_WARNINGS_AS_ERRORS)
        target_compile_options(felis_warnings INTERFACE -Werror)
    endif()
endif()

# the engine itself, as a library, so the tests can use the same code as the program
add_library(felis_core STATIC
    src/version.cpp
)
target_include_directories(felis_core PUBLIC include)  # #include "felis/..."
target_compile_definitions(felis_core PRIVATE FELIS_VERSION="${PROJECT_VERSION}")
target_link_libraries(felis_core PRIVATE felis_warnings)

# the program the GUI and web app will start
add_executable(felis src/main.cpp)
target_link_libraries(felis PRIVATE felis_core felis_warnings)

if(FELIS_BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.tar.gz
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # MSVC: same runtime library as our code
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    enable_testing()
    add_executable(felis_tests
        tests/test_version.cpp
        tests/test_types.cpp
        tests/test_bitboard.cpp
    )
    target_link_libraries(felis_tests PRIVATE felis_core felis_warnings GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(felis_tests)
endif()
