add_library(trillion_core_runtime STATIC
    src/ApiVersion.cpp
    src/CapabilitySet.cpp
    src/Lifecycle.cpp
    src/NativeTarget.cpp
    src/RuntimeProfile.cpp
    src/ConsolePlatformAdapter.cpp
    src/PlatformTarget.cpp
)

target_include_directories(trillion_core_runtime
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(trillion_core_runtime PUBLIC cxx_std_20)
trillion_enable_warnings(trillion_core_runtime)

if(TRILLION_BUILD_TESTS)
    add_executable(trillion_core_runtime_foundation_tests
        tests/foundation_tests.cpp
    )
    target_link_libraries(trillion_core_runtime_foundation_tests
        PRIVATE trillion_core_runtime
    )
    trillion_enable_warnings(trillion_core_runtime_foundation_tests)
    add_test(
        NAME trillion_core_runtime_foundation_tests
        COMMAND trillion_core_runtime_foundation_tests
    )

    add_executable(trillion_core_runtime_portability_tests
        tests/portability_tests.cpp
    )
    target_link_libraries(trillion_core_runtime_portability_tests
        PRIVATE trillion_core_runtime
    )
    trillion_enable_warnings(trillion_core_runtime_portability_tests)
    add_test(
        NAME trillion_core_runtime_portability_tests
        COMMAND trillion_core_runtime_portability_tests
    )

    add_executable(trillion_core_runtime_profile_tests
        tests/runtime_profile_tests.cpp
    )
    target_link_libraries(trillion_core_runtime_profile_tests
        PRIVATE trillion_core_runtime
    )
    trillion_enable_warnings(trillion_core_runtime_profile_tests)
    add_test(
        NAME trillion_core_runtime_profile_tests
        COMMAND trillion_core_runtime_profile_tests
    )

    add_executable(trillion_core_runtime_console_adapter_tests
        tests/console_adapter_tests.cpp
    )
    target_link_libraries(trillion_core_runtime_console_adapter_tests
        PRIVATE trillion_core_runtime
    )
    trillion_enable_warnings(trillion_core_runtime_console_adapter_tests)
    add_test(
        NAME trillion_core_runtime_console_adapter_tests
        COMMAND trillion_core_runtime_console_adapter_tests
    )
endif()
