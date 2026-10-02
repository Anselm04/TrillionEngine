#include <sel4/sel4.h>
#include <sel4runtime.h>

static void trillion_debug_write(const char *text)
{
    while (*text != '\0') {
        seL4_DebugPutChar(*text++);
    }
}

int main(void)
{
    seL4_BootInfo *bootinfo = sel4runtime_bootinfo();

    if (bootinfo == NULL || bootinfo->ipcBuffer == NULL) {
        trillion_debug_write("TRILLION_SEL4_BOOTINFO_FAILED\n");
        for (;;) {
            seL4_Yield();
        }
    }

    /*
     * This is an actual seL4 kernel syscall. The success marker is emitted
     * only after the root task has entered through seL4 and completed it.
     */
    seL4_Yield();

    trillion_debug_write("TRILLION_SEL4_ROOTSERVER_BOOT_OK\n");
    trillion_debug_write("TRILLION_SEL4_BOOTINFO_OK\n");
    trillion_debug_write("TRILLION_SEL4_SYSCALL_OK\n");

    for (;;) {
        seL4_Yield();
    }
}
