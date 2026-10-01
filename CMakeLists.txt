cmake_minimum_required(VERSION 3.24)
project(TrillionEngine VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(TRILLION_BUILD_TESTS "Build TrillionEngine tests" ON)

function(trillion_enable_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
endfunction()

add_library(trillion_core STATIC
    engine/core/src/Engine.cpp
    engine/core/src/ModuleRegistry.cpp
)
target_include_directories(trillion_core
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/engine/core/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(trillion_core PUBLIC cxx_std_20)
trillion_enable_warnings(trillion_core)

add_library(trillion_platform STATIC
    engine/platform/src/Clock.cpp
    engine/platform/src/HeadlessWindow.cpp
    engine/platform/src/InputState.cpp
)
target_include_directories(trillion_platform
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/engine/platform/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(trillion_platform PUBLIC cxx_std_20)
trillion_enable_warnings(trillion_platform)

add_executable(trillion_sandbox apps/sandbox/main.cpp)
target_link_libraries(trillion_sandbox PRIVATE trillion_core trillion_platform)
trillion_enable_warnings(trillion_sandbox)

if(TRILLION_BUILD_TESTS)
    enable_testing()

    add_executable(trillion_core_tests tests/core_tests.cpp)
    target_link_libraries(trillion_core_tests PRIVATE trillion_core)
    trillion_enable_warnings(trillion_core_tests)
    add_test(NAME trillion_core_tests COMMAND trillion_core_tests)

    add_executable(trillion_platform_tests tests/platform_tests.cpp)
    target_link_libraries(trillion_platform_tests PRIVATE trillion_platform)
    trillion_enable_warnings(trillion_platform_tests)
    add_test(NAME trillion_platform_tests COMMAND trillion_platform_tests)
endif()
