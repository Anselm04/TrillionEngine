#include <sel4/sel4.h>
#include <sel4utils/process.h>

#include <stdint.h>

enum {
    kExpectedEndpointSlot = SEL4UTILS_FIRST_FREE
};

int main(void)
{
    const seL4_MessageInfo_t message = seL4_MessageInfo_new(0, 0, 0, 1);
    seL4_SetMR(0, (seL4_Word)0x5452494cU);
    seL4_Send((seL4_CPtr)kExpectedEndpointSlot, message);

    for (;;) {
        seL4_Yield();
    }
}
