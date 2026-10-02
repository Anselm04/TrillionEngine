cmake_minimum_required(VERSION 3.16.0)

add_executable(trillion-root EXCLUDE_FROM_ALL src/main.c)

target_link_libraries(
    trillion-root
    PUBLIC
        sel4_autoconf
        muslc
        sel4
        sel4runtime
)

target_compile_options(trillion-root PRIVATE -Wall -Wextra -Werror)

include(rootserver)
DeclareRootserver(trillion-root)
