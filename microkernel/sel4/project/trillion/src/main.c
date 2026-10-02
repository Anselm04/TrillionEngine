#include <sel4/sel4.h>
#include <sel4runtime.h>

static void trillion_exit(int code)
{
    (void)code;
    (void)seL4_TCB_Suspend(seL4_CapInitThreadTCB);
    for (;;) {
        seL4_Yield();
    }
}

int main(void)
{
    static char boot_message[] = "TRILLION_SEL4_ROOT_TASK_BOOT_OK\n";
    static char enforcement_message[] = "TRILLION_SEL4_KERNEL_BOUNDARY_ACTIVE\n";

    sel4runtime_set_exit(trillion_exit);

    seL4_DebugPutString(boot_message);
    seL4_DebugPutString(enforcement_message);

    for (;;) {
        seL4_Yield();
    }
}
