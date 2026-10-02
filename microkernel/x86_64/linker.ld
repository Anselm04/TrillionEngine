ENTRY(_start)

SECTIONS
{
    . = 1M;

    .multiboot2 ALIGN(8) : {
        KEEP(*(.multiboot2))
    }

    .text ALIGN(4K) : {
        *(.text.boot)
        *(.text .text.*)
    }

    .rodata ALIGN(4K) : {
        *(.rodata .rodata.*)
    }

    .data ALIGN(4K) : {
        *(.data .data.*)
    }

    .bss ALIGN(4K) (NOLOAD) : {
        *(COMMON)
        *(.bss .bss.*)
    }

    .usertext ALIGN(4K) : {
        __user_text_start = .;
        KEEP(*(.usertext))
        . = ALIGN(4K);
        __user_text_end = .;
    }

    .userstack ALIGN(4K) (NOLOAD) : {
        __user_stack_start = .;
        . += 4K;
        __user_stack_end = .;
    }

    __kernel_image_end = .;
}
