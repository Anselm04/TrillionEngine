cmake_minimum_required(VERSION 3.24)
project(TrillionEngine VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(TRILLION_BUILD_TESTS "Build TrillionEngine tests" ON)

if(TRILLION_BUILD_TESTS)
    enable_testing()
endif()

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

add_library(trillion_domains STATIC
    engine/domains/DomainRegistry.cpp
)
target_include_directories(trillion_domains
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/engine/domains>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(trillion_domains PUBLIC cxx_std_20)
trillion_enable_warnings(trillion_domains)

add_subdirectory(engine/domains/01_core_runtime)

add_library(trillion_isolation_security STATIC
    engine/security/isolation/src/Isolation.cpp
    engine/security/isolation/src/FilesystemBroker.cpp
    engine/security/isolation/src/DeviceFilesystemIsolation.cpp
    engine/security/isolation/src/WorkloadSupervisor.cpp
    engine/security/isolation/src/NativeSandboxBackend.cpp
    engine/security/isolation/src/LinuxSandboxBackend.cpp
    engine/security/isolation/src/WindowsSandboxBackend.cpp
    engine/security/isolation/src/MacOSSandboxBackend.cpp
)
target_include_directories(trillion_isolation_security
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/engine/security/isolation/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(trillion_isolation_security PUBLIC cxx_std_20)
trillion_enable_warnings(trillion_isolation_security)

if(WIN32)
    target_link_libraries(trillion_isolation_security PRIVATE userenv advapi32)
endif()

add_library(trillion_third_party_boundary STATIC
    engine/integrations/third_party/src/Gatekeeper.cpp
)
target_include_directories(trillion_third_party_boundary
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/engine/integrations/third_party/include>
        $<INSTALL_INTERFACE:include>
)
target_compile_features(trillion_third_party_boundary PUBLIC cxx_std_20)
trillion_enable_warnings(trillion_third_party_boundary)

add_executable(trillion_sandbox apps/sandbox/main.cpp)
target_link_libraries(trillion_sandbox PRIVATE trillion_core trillion_platform trillion_domains)
trillion_enable_warnings(trillion_sandbox)

if(TRILLION_BUILD_TESTS)
    add_executable(trillion_core_tests tests/core_tests.cpp)
    target_link_libraries(trillion_core_tests PRIVATE trillion_core)
    trillion_enable_warnings(trillion_core_tests)
    add_test(NAME trillion_core_tests COMMAND trillion_core_tests)

    add_executable(trillion_platform_tests tests/platform_tests.cpp)
    target_link_libraries(trillion_platform_tests PRIVATE trillion_platform)
    trillion_enable_warnings(trillion_platform_tests)
    add_test(NAME trillion_platform_tests COMMAND trillion_platform_tests)

    add_executable(trillion_domain_registry_tests tests/domain_registry_tests.cpp)
    target_link_libraries(trillion_domain_registry_tests PRIVATE trillion_domains)
    trillion_enable_warnings(trillion_domain_registry_tests)
    add_test(NAME trillion_domain_registry_tests COMMAND trillion_domain_registry_tests)

    add_executable(trillion_isolation_security_tests tests/isolation_security_tests.cpp)
    target_link_libraries(trillion_isolation_security_tests PRIVATE trillion_isolation_security)
    target_include_directories(trillion_isolation_security_tests PRIVATE tests)
    trillion_enable_warnings(trillion_isolation_security_tests)
    add_test(NAME trillion_isolation_security_tests COMMAND trillion_isolation_security_tests)

    add_executable(trillion_filesystem_broker_tests tests/filesystem_broker_tests.cpp)
    target_link_libraries(trillion_filesystem_broker_tests PRIVATE trillion_isolation_security)
    target_include_directories(trillion_filesystem_broker_tests PRIVATE tests)
    trillion_enable_warnings(trillion_filesystem_broker_tests)
    add_test(NAME trillion_filesystem_broker_tests COMMAND trillion_filesystem_broker_tests)

    add_executable(trillion_sandbox_filesystem_probe tests/sandbox_filesystem_probe.cpp)
    trillion_enable_warnings(trillion_sandbox_filesystem_probe)

    add_executable(trillion_native_sandbox_backend_tests tests/native_sandbox_backend_tests.cpp)
    target_link_libraries(trillion_native_sandbox_backend_tests PRIVATE trillion_isolation_security)
    target_include_directories(trillion_native_sandbox_backend_tests PRIVATE tests)
    add_dependencies(
        trillion_native_sandbox_backend_tests
        trillion_sandbox_filesystem_probe
    )
    trillion_enable_warnings(trillion_native_sandbox_backend_tests)
    add_test(NAME trillion_native_sandbox_backend_tests COMMAND trillion_native_sandbox_backend_tests)

    add_executable(trillion_third_party_boundary_tests tests/third_party_boundary_tests.cpp)
    target_link_libraries(trillion_third_party_boundary_tests PRIVATE trillion_third_party_boundary)
    target_include_directories(trillion_third_party_boundary_tests PRIVATE tests)
    trillion_enable_warnings(trillion_third_party_boundary_tests)
    add_test(NAME trillion_third_party_boundary_tests COMMAND trillion_third_party_boundary_tests)
endif()
