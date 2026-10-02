cmake_minimum_required(VERSION 3.16.0)

add_executable(trillion-ipc-probe src/ipc_probe.c)
target_link_libraries(
    trillion-ipc-probe
    PRIVATE
        sel4
        muslc
        utils
        sel4muslcsys
        sel4utils
)
target_compile_options(trillion-ipc-probe PRIVATE -Wall -Wextra -Werror)

add_executable(trillion-memory-probe src/memory_probe.c)
target_link_libraries(
    trillion-memory-probe
    PRIVATE
        sel4
        muslc
        utils
        sel4muslcsys
        sel4utils
)
target_compile_options(trillion-memory-probe PRIVATE -Wall -Wextra -Werror)

include(cpio)
MakeCPIO(
    trillion-security-archive.o
    "$<TARGET_FILE:trillion-ipc-probe>"
    "$<TARGET_FILE:trillion-memory-probe>"
)

add_executable(
    trillion-root
    EXCLUDE_FROM_ALL
    trillion-security-archive.o
    src/main.c
)

target_link_libraries(
    trillion-root
    PUBLIC
        sel4_autoconf
        sel4runtime
        sel4
        muslc
        utils
        sel4muslcsys
        sel4platsupport
        sel4utils
        sel4debug
        sel4allocman
)

target_compile_options(trillion-root PRIVATE -Wall -Wextra -Werror)

include(rootserver)
DeclareRootserver(trillion-root)
