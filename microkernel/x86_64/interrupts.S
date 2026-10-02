.section .text,"ax"
.code64
.global page_fault_entry
.type page_fault_entry, @function
page_fault_entry:
    cld
    push %rax
    push %rcx
    push %rdx
    push %rsi
    push %rdi
    push %r8
    push %r9
    push %r10
    push %r11

    mov 72(%rsp), %rdi
    mov %cr2, %rsi
    .extern trillion_page_fault
    call trillion_page_fault

1:
    cli
    hlt
    jmp 1b
