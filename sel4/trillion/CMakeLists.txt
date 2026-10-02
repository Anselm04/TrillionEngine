cmake_minimum_required(VERSION 3.16.0)

project(trillion-sel4-rootserver C)

find_package(musllibc REQUIRED)

musllibc_setup_build_environment_with_sel4runtime()
sel4_import_libsel4()

add_executable(trillion-sel4-rootserver src/main.c)
target_compile_options(trillion-sel4-rootserver PRIVATE -Wall -Wextra -Werror)
target_link_libraries(
    trillion-sel4-rootserver
    PRIVATE
        sel4runtime
        sel4
        muslc
)

include(rootserver)
DeclareRootserver(trillion-sel4-rootserver)

if(SIMULATION)
    include(simulation)
    SetSimulationScriptProperty(MEM_SIZE "512M")
    GenerateSimulateScript()
endif()
