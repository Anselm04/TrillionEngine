cmake_minimum_required(VERSION 3.16.0)

set(project_dir "${CMAKE_CURRENT_LIST_DIR}")
file(GLOB project_modules "${project_dir}/projects/*")

list(APPEND CMAKE_MODULE_PATH
    "${project_dir}/kernel"
    "${project_dir}/tools/seL4/cmake-tool/helpers"
    ${project_modules}
)

set(SEL4_CONFIG_DEFAULT_ADVANCED ON)

include(application_settings)

set(SIMULATION ON CACHE BOOL "Build for QEMU simulation" FORCE)
set(PLATFORM "x86_64" CACHE STRING "seL4 platform" FORCE)

correct_platform_strings()

find_package(seL4 REQUIRED)
sel4_configure_platform_settings()

ApplyCommonSimulationSettings(${KernelSel4Arch})

set(KernelDebugBuild ON CACHE BOOL "" FORCE)
set(KernelPrinting ON CACHE BOOL "" FORCE)
set(KernelVerificationBuild OFF CACHE BOOL "" FORCE)
set(KernelMaxNumNodes 1 CACHE STRING "" FORCE)
set(KernelIsMCS OFF CACHE BOOL "" FORCE)
