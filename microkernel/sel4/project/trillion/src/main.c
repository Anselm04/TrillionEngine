#include <sel4/sel4.h>
#include <sel4runtime.h>

#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
#include <allocman/allocman.h>
#include <allocman/bootstrap.h>
#include <allocman/vka.h>
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#include <sel4platsupport/bootinfo.h>
#include <sel4utils/process.h>
#include <sel4utils/vspace.h>
#include <simple/simple.h>
#include <simple-default/simple-default.h>
#include <vka/object.h>
#include <vspace/vspace.h>

#include <stdint.h>
#include <stddef.h>

enum {
    kAllocatorStaticPoolSize = 10 * (1u << seL4_PageBits),
    kAllocatorVirtualPoolSize = 100 * (1u << seL4_PageBits),
    kIpcBadge = 0x5452,
    kIpcMessage = 0x5452494c
};

static char allocator_memory[kAllocatorStaticPoolSize];
static sel4utils_alloc_data_t root_vspace_data;

static void print_marker(char *message)
{
    seL4_DebugPutString(message);
}

[[noreturn]] static void fail(char *message)
{
    print_marker(message);
    (void)seL4_TCB_Suspend(seL4_CapInitThreadTCB);
    for (;;) {
        seL4_Yield();
    }
}

static void trillion_exit(int code)
{
    (void)code;
    fail("TRILLION_SEL4_UNEXPECTED_ROOT_EXIT\n");
}

static void initialise_root_allocators(
    seL4_BootInfo **boot_info,
    simple_t *simple,
    allocman_t **allocman,
    vka_t *vka,
    vspace_t *vspace)
{
    *boot_info = platsupport_get_bootinfo();
    if (*boot_info == NULL) {
        fail("TRILLION_SEL4_FAIL_BOOTINFO\n");
    }

    simple_default_init_bootinfo(simple, *boot_info);

    *allocman = bootstrap_use_current_simple(
        simple,
        kAllocatorStaticPoolSize,
        allocator_memory);
    if (*allocman == NULL) {
        fail("TRILLION_SEL4_FAIL_ALLOCMAN\n");
    }

    allocman_make_vka(vka, *allocman);

    if (sel4utils_bootstrap_vspace_with_bootinfo_leaky(
            vspace,
            &root_vspace_data,
            simple_get_pd(simple),
            vka,
            *boot_info) != 0) {
        fail("TRILLION_SEL4_FAIL_VSPACE\n");
    }

    void *virtual_pool = NULL;
    const reservation_t reservation = vspace_reserve_range(
        vspace,
        kAllocatorVirtualPoolSize,
        seL4_AllRights,
        1,
        &virtual_pool);

    if (reservation.res == NULL || virtual_pool == NULL) {
        fail("TRILLION_SEL4_FAIL_VIRTUAL_POOL\n");
    }

    bootstrap_configure_virtual_pool(
        *allocman,
        virtual_pool,
        kAllocatorVirtualPoolSize,
        simple_get_pd(simple));
}

static void prove_capability_delegation(
    simple_t *simple,
    vka_t *vka,
    vspace_t *vspace)
{
    sel4utils_process_t child;
    sel4utils_process_config_t config =
        process_config_default_simple(
            simple,
            "trillion-ipc-probe",
            seL4_MaxPrio);
    config = process_config_auth(config, simple_get_tcb(simple));

    if (sel4utils_configure_process_custom(
            &child,
            vka,
            vspace,
            config) != 0) {
        fail("TRILLION_SEL4_FAIL_IPC_PROCESS_CONFIG\n");
    }

    vka_object_t endpoint = {0};
    if (vka_alloc_endpoint(vka, &endpoint) != 0) {
        fail("TRILLION_SEL4_FAIL_IPC_ENDPOINT\n");
    }

    cspacepath_t endpoint_path;
    vka_cspace_make_path(vka, endpoint.cptr, &endpoint_path);

    const seL4_CPtr delegated =
        sel4utils_mint_cap_to_process(
            &child,
            endpoint_path,
            seL4_CanWrite,
            kIpcBadge);

    if (delegated != SEL4UTILS_FIRST_FREE) {
        fail("TRILLION_SEL4_FAIL_CAP_DELEGATION\n");
    }

    if (sel4utils_spawn_process_v(
            &child,
            vka,
            vspace,
            0,
            NULL,
            1) != 0) {
        fail("TRILLION_SEL4_FAIL_IPC_PROCESS_START\n");
    }

    seL4_Word badge = 0;
    const seL4_MessageInfo_t message =
        seL4_Recv(endpoint.cptr, &badge);

    if (badge != kIpcBadge ||
        seL4_MessageInfo_get_label(message) != 0 ||
        seL4_MessageInfo_get_length(message) != 1 ||
        seL4_GetMR(0) != (seL4_Word)kIpcMessage) {
        fail("TRILLION_SEL4_FAIL_CAPABILITY_PROOF\n");
    }

    print_marker("TRILLION_SEL4_CAPABILITY_DELEGATION_OK\n");
    sel4utils_destroy_process(&child, vka);
    vka_free_object(vka, &endpoint);
}

static void prove_memory_isolation(
    simple_t *simple,
    vka_t *vka,
    vspace_t *vspace)
{
    sel4utils_process_t child;
    sel4utils_process_config_t config =
        process_config_default_simple(
            simple,
            "trillion-memory-probe",
            seL4_MaxPrio);
    config = process_config_auth(config, simple_get_tcb(simple));

    if (sel4utils_configure_process_custom(
            &child,
            vka,
            vspace,
            config) != 0) {
        fail("TRILLION_SEL4_FAIL_MEMORY_PROCESS_CONFIG\n");
    }

    void *root_only_page = NULL;
    for (unsigned attempt = 0; attempt < 16; ++attempt) {
        root_only_page =
            vspace_new_pages(
                vspace,
                seL4_AllRights,
                1,
                seL4_PageBits);

        if (root_only_page == NULL) {
            fail("TRILLION_SEL4_FAIL_ROOT_ONLY_PAGE\n");
        }

        if (vspace_get_cap(&child.vspace, root_only_page) == seL4_CapNull) {
            break;
        }

        root_only_page = NULL;
    }

    if (root_only_page == NULL ||
        vspace_get_cap(&child.vspace, root_only_page) != seL4_CapNull) {
        fail("TRILLION_SEL4_FAIL_CHILD_MAPPING_CHECK\n");
    }

    *((volatile uintptr_t *)root_only_page) =
        (uintptr_t)0x5452494c4c494f4eULL;

    char argument_storage[1][WORD_STRING_SIZE];
    char *arguments[2];
    arguments[0] = "trillion-memory-probe";
    arguments[1] = argument_storage[0];
    sel4utils_create_word_args(
        argument_storage,
        &arguments[1],
        1,
        (seL4_Word)(uintptr_t)root_only_page);

    if (sel4utils_spawn_process_v(
            &child,
            vka,
            vspace,
            2,
            arguments,
            1) != 0) {
        fail("TRILLION_SEL4_FAIL_MEMORY_PROCESS_START\n");
    }

    seL4_Word badge = 0;
    const seL4_MessageInfo_t fault =
        seL4_Recv(child.fault_endpoint.cptr, &badge);
    (void)badge;

    if (seL4_MessageInfo_get_label(fault) != seL4_Fault_VMFault) {
        fail("TRILLION_SEL4_FAIL_EXPECTED_VMFAULT\n");
    }

    const seL4_Word fault_address = seL4_GetMR(seL4_VMFault_Addr);
    if (fault_address != (seL4_Word)(uintptr_t)root_only_page) {
        fail("TRILLION_SEL4_FAIL_VMFAULT_ADDRESS\n");
    }

    print_marker("TRILLION_SEL4_MEMORY_ISOLATION_OK\n");

    sel4utils_destroy_process(&child, vka);
    vspace_unmap_pages(
        vspace,
        root_only_page,
        1,
        seL4_PageBits,
        VSPACE_FREE);
}

int main(void)
{
    sel4runtime_set_exit(trillion_exit);

    print_marker("TRILLION_SEL4_ROOT_TASK_BOOT_OK\n");
    print_marker("TRILLION_SEL4_KERNEL_BOUNDARY_ACTIVE\n");

    seL4_BootInfo *boot_info = NULL;
    simple_t simple;
    allocman_t *allocman = NULL;
    vka_t vka;
    vspace_t vspace;

    initialise_root_allocators(
        &boot_info,
        &simple,
        &allocman,
        &vka,
        &vspace);
    (void)boot_info;
    (void)allocman;

    prove_capability_delegation(&simple, &vka, &vspace);
    prove_memory_isolation(&simple, &vka, &vspace);

    print_marker("TRILLION_SEL4_SECURITY_FOUNDATION_SLICE_OK\n");

    for (;;) {
        seL4_Yield();
    }
}
