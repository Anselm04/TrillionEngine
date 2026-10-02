.set MB2_MAGIC, 0xE85250D6
.set MB2_ARCH, 0
.set MB2_HEADER_LENGTH, multiboot_header_end - multiboot_header
.set MB2_CHECKSUM, -(MB2_MAGIC + MB2_ARCH + MB2_HEADER_LENGTH)

.section .multiboot2,"a"
.align 8
multiboot_header:
    .long MB2_MAGIC
    .long MB2_ARCH
    .long MB2_HEADER_LENGTH
    .long MB2_CHECKSUM
    .short 0
    .short 0
    .long 8
multiboot_header_end:

.section .bss
.align 4096
.global pml4_table
pml4_table:
    .skip 4096
.global pdpt_table
pdpt_table:
    .skip 4096
.global pd_table
pd_table:
    .skip 4096
.global pt_low_table
pt_low_table:
    .skip 4096

.align 16
stack_bottom:
    .skip 16384
stack_top:

.align 16
.global kernel_stack_top
kernel_stack_bottom:
    .skip 16384
kernel_stack_top:

.section .text.boot,"ax"
.code32
.global _start
.type _start, @function
_start:
    cli
    mov $stack_top, %esp

    mov $pml4_table, %edi
    xor %eax, %eax
    mov $(4096 * 4 / 4), %ecx
    rep stosl

    mov $pdpt_table, %eax
    or $0x7, %eax
    mov %eax, pml4_table

    mov $pd_table, %eax
    or $0x7, %eax
    mov %eax, pdpt_table

    mov $pt_low_table, %eax
    or $0x7, %eax
    mov %eax, pd_table

    xor %ecx, %ecx
1:
    mov %ecx, %eax
    shl $12, %eax
    or $0x3, %eax
    mov %eax, pt_low_table(,%ecx,8)
    movl $0, pt_low_table+4(,%ecx,8)
    inc %ecx
    cmp $512, %ecx
    jne 1b

    mov %cr4, %eax
    or $(1 << 5), %eax
    mov %eax, %cr4

    mov $pml4_table, %eax
    mov %eax, %cr3

    mov $0xC0000080, %ecx
    rdmsr
    or $((1 << 8) | (1 << 11)), %eax
    wrmsr

    mov %cr0, %eax
    or $((1 << 31) | (1 << 16)), %eax
    mov %eax, %cr0

    lgdt gdt64_pointer
    ljmp $0x08, $long_mode_entry

.code64
long_mode_entry:
    mov $0x10, %ax
    mov %ax, %ds
    mov %ax, %es
    mov %ax, %ss
    xor %ax, %ax
    mov %ax, %fs
    mov %ax, %gs
    lea stack_top(%rip), %rsp

    .extern trillion_kernel_main
    call trillion_kernel_main
2:
    cli
    hlt
    jmp 2b

.section .rodata
.align 8
gdt64:
    .quad 0x0000000000000000
    .quad 0x00AF9A000000FFFF
    .quad 0x00CF92000000FFFF
    .quad 0x00CFF2000000FFFF
    .quad 0x00AFFA000000FFFF
    .quad 0x0000000000000000
    .quad 0x0000000000000000
gdt64_end:

gdt64_pointer:
    .word gdt64_end - gdt64 - 1
    .quad gdt64

.global gdt64
.global gdt64_pointer

.section .usertext,"ax"
.global trillion_user_probe
trillion_user_probe:
    movabs $trillion_kernel_secret, %rax
    mov (%rax), %rax
    ud2
