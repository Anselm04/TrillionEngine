cmake_minimum_required(VERSION 3.16.0)

include(settings.cmake)

project(trillion_sel4 C CXX ASM)

find_package(seL4 REQUIRED)
sel4_import_kernel()

find_package(musllibc REQUIRED)
musllibc_setup_build_environment_with_sel4runtime()
sel4_import_libsel4()

find_package(util_libs REQUIRED)
util_libs_import_libraries()

find_package(seL4_libs REQUIRED)
sel4_libs_import_libraries()

find_package(sel4_projects_libs REQUIRED)
sel4_projects_libs_import_libraries()

add_subdirectory(trillion)

if(SIMULATION)
    include(simulation)
    if(KernelSel4ArchX86_64)
        SetSimulationScriptProperty(MEM_SIZE "512M")
    endif()
    GenerateSimulateScript()
endif()
