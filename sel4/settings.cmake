cmake_minimum_required(VERSION 3.16.0)

set(project_dir "${CMAKE_CURRENT_LIST_DIR}")
file(GLOB project_modules "${project_dir}/projects/*")
list(APPEND CMAKE_MODULE_PATH
    "${project_dir}/kernel"
    "${project_dir}/tools/seL4/cmake-tool/helpers/"
    "${project_dir}/tools/seL4/elfloader-tool/"
    ${project_modules}
)

set(SEL4_CONFIG_DEFAULT_ADVANCED ON)

include(application_settings)

set(PLATFORM "x86_64" CACHE STRING "Trillion seL4 target platform")
set(SIMULATION ON CACHE BOOL "Build a QEMU-simulatable Trillion seL4 image")
set(RELEASE OFF CACHE BOOL "Performance-optimised kernel build")
set(VERIFICATION OFF CACHE BOOL "Verification-oriented kernel configuration")

correct_platform_strings()

find_package(seL4 REQUIRED)
sel4_configure_platform_settings()

if(SIMULATION)
    ApplyCommonSimulationSettings(${KernelSel4Arch})
endif()

# Boot evidence is emitted through the seL4 debug console in this first
# integration slice. These options are explicit so CI cannot silently build a
# kernel that suppresses the root-task proof markers.
set(KernelPrinting ON CACHE BOOL "Enable kernel/debug console output" FORCE)
set(KernelDebugBuild ON CACHE BOOL "Enable seL4 debug syscalls for boot proof" FORCE)
set(KernelNumDomains 1 CACHE STRING "Trillion initial domain count" FORCE)
set(KernelMaxNumNodes 1 CACHE STRING "Trillion initial CPU node count" FORCE)
