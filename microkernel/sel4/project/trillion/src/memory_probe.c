#include <sel4/sel4.h>

#include <stdint.h>
#include <stdlib.h>

int main(int argc, char **argv)
{
    if (argc != 2 || argv == NULL || argv[1] == NULL) {
        for (;;) {
            seL4_Yield();
        }
    }

    const uintptr_t target =
        (uintptr_t)strtoull(argv[1], NULL, 0);

    volatile const uintptr_t *const forbidden =
        (volatile const uintptr_t *)target;

    volatile uintptr_t value = *forbidden;
    (void)value;

    for (;;) {
        seL4_Yield();
    }
}
