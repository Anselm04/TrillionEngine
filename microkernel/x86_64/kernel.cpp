#include <stdint.h>
#include <stddef.h>

extern "C" {
extern uint64_t pt_low_table[];
extern uint8_t __user_text_start[];
extern uint8_t __user_text_end[];
extern uint8_t __user_stack_start[];
extern uint8_t __user_stack_end[];
extern uint8_t kernel_stack_top[];
extern uint8_t gdt64[];
extern void page_fault_entry();
extern void trillion_user_probe();
}

namespace {
constexpr uint16_t kCom1 = 0x3F8;
constexpr uint64_t kPagePresent = 1ull << 0;
constexpr uint64_t kPageWritable = 1ull << 1;
constexpr uint64_t kPageUser = 1ull << 2;
constexpr uint64_t kPageNx = 1ull << 63;
constexpr uint16_t kKernelCodeSelector = 0x08;
constexpr uint16_t kUserDataSelector = 0x18 | 3;
constexpr uint16_t kUserCodeSelector = 0x20 | 3;
constexpr uint16_t kTssSelector = 0x28;

struct [[gnu::packed]] IdtEntry {
    uint16_t offsetLow;
    uint16_t selector;
    uint8_t ist;
    uint8_t typeAttributes;
    uint16_t offsetMid;
    uint32_t offsetHigh;
    uint32_t zero;
};

struct [[gnu::packed]] DescriptorTablePointer {
    uint16_t limit;
    uint64_t base;
};

struct [[gnu::packed]] Tss64 {
    uint32_t reserved0;
    uint64_t rsp0;
    uint64_t rsp1;
    uint64_t rsp2;
    uint64_t reserved1;
    uint64_t ist1;
    uint64_t ist2;
    uint64_t ist3;
    uint64_t ist4;
    uint64_t ist5;
    uint64_t ist6;
    uint64_t ist7;
    uint64_t reserved2;
    uint16_t reserved3;
    uint16_t iomapBase;
};

alignas(16) IdtEntry gIdt[256]{};
alignas(16) Tss64 gTss{};

static inline void outb(uint16_t port, uint8_t value) {
    asm volatile("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port) {
    uint8_t value;
    asm volatile("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

void serialInit() {
    outb(kCom1 + 1, 0x00);
    outb(kCom1 + 3, 0x80);
    outb(kCom1 + 0, 0x01);
    outb(kCom1 + 1, 0x00);
    outb(kCom1 + 3, 0x03);
    outb(kCom1 + 2, 0xC7);
    outb(kCom1 + 4, 0x0B);
}

void serialPut(char c) {
    while ((inb(kCom1 + 5) & 0x20) == 0) {}
    outb(kCom1, static_cast<uint8_t>(c));
}

void serialWrite(const char* text) {
    while (*text != '\0') {
        serialPut(*text++);
    }
}

[[noreturn]] void halt(const char* reason) {
    serialWrite(reason);
    for (;;) {
        asm volatile("cli; hlt");
    }
}

uintptr_t pageIndex(const void* address) {
    return (reinterpret_cast<uintptr_t>(address) >> 12) & 0x1FFu;
}

void setUserPage(const void* address, bool writable, bool executable) {
    const uintptr_t raw = reinterpret_cast<uintptr_t>(address);
    if (raw >= 0x200000ull) {
        halt("TRILLION_MICROKERNEL_BAD_USER_PAGE\n");
    }

    uint64_t flags = kPagePresent | kPageUser;
    if (writable) {
        flags |= kPageWritable;
    }
    if (!executable) {
        flags |= kPageNx;
    }
    pt_low_table[pageIndex(address)] = (raw & ~0xFFFull) | flags;
}

void flushTlb() {
    uint64_t cr3;
    asm volatile("mov %%cr3, %0" : "=r"(cr3));
    asm volatile("mov %0, %%cr3" : : "r"(cr3) : "memory");
}

void setIdtGate(uint8_t vector, void (*handler)()) {
    const uint64_t addr = reinterpret_cast<uint64_t>(handler);
    auto& entry = gIdt[vector];
    entry.offsetLow = static_cast<uint16_t>(addr & 0xFFFFu);
    entry.selector = kKernelCodeSelector;
    entry.ist = 0;
    entry.typeAttributes = 0x8E;
    entry.offsetMid = static_cast<uint16_t>((addr >> 16) & 0xFFFFu);
    entry.offsetHigh = static_cast<uint32_t>((addr >> 32) & 0xFFFFFFFFu);
    entry.zero = 0;
}

void loadIdt() {
    const DescriptorTablePointer idtr{
        static_cast<uint16_t>(sizeof(gIdt) - 1),
        reinterpret_cast<uint64_t>(&gIdt[0])
    };
    asm volatile("lidt %0" : : "m"(idtr));
}

void installTss() {
    gTss.rsp0 = reinterpret_cast<uint64_t>(kernel_stack_top);
    gTss.iomapBase = sizeof(Tss64);

    const uint64_t base = reinterpret_cast<uint64_t>(&gTss);
    const uint32_t limit = sizeof(Tss64) - 1;

    uint64_t low = 0;
    low |= (limit & 0xFFFFull);
    low |= (base & 0xFFFFFFull) << 16;
    low |= 0x89ull << 40;
    low |= ((limit >> 16) & 0xFull) << 48;
    low |= ((base >> 24) & 0xFFull) << 56;
    const uint64_t high = base >> 32;

    auto* descriptors = reinterpret_cast<uint64_t*>(gdt64);
    descriptors[5] = low;
    descriptors[6] = high;

    asm volatile("ltr %0" : : "r"(kTssSelector));
}

[[noreturn]] void enterUserMode() {
    const uint64_t userRsp = reinterpret_cast<uint64_t>(__user_stack_end) - 16;
    const uint64_t userRip = reinterpret_cast<uint64_t>(&trillion_user_probe);

    asm volatile(
        "pushq %[uds]\n"
        "pushq %[rsp]\n"
        "pushfq\n"
        "pushq %[ucs]\n"
        "pushq %[rip]\n"
        "iretq\n"
        :
        : [uds] "r"(static_cast<uint64_t>(kUserDataSelector)),
          [rsp] "r"(userRsp),
          [ucs] "r"(static_cast<uint64_t>(kUserCodeSelector)),
          [rip] "r"(userRip)
        : "memory"
    );
    __builtin_unreachable();
}
}

extern "C" volatile uint64_t trillion_kernel_secret = 0x5452494C4C494F4Eull;

extern "C" [[noreturn]] void trillion_page_fault(
    uint64_t errorCode,
    uint64_t faultAddress) {
    const bool fromUser = (errorCode & (1ull << 2)) != 0;
    const uintptr_t secret =
        reinterpret_cast<uintptr_t>(&trillion_kernel_secret);

    if (fromUser &&
        faultAddress >= (secret & ~0xFFFull) &&
        faultAddress < ((secret & ~0xFFFull) + 0x1000ull)) {
        halt("TRILLION_MICROKERNEL_USER_MEMORY_BLOCKED\n");
    }

    halt("TRILLION_MICROKERNEL_UNEXPECTED_PAGE_FAULT\n");
}

extern "C" [[noreturn]] void trillion_kernel_main() {
    serialInit();
    serialWrite("TRILLION_MICROKERNEL_BOOT_OK\n");

    setIdtGate(14, &page_fault_entry);
    loadIdt();
    installTss();

    for (uintptr_t p = reinterpret_cast<uintptr_t>(__user_text_start);
         p < reinterpret_cast<uintptr_t>(__user_text_end);
         p += 0x1000ull) {
        setUserPage(reinterpret_cast<void*>(p), false, true);
    }

    for (uintptr_t p = reinterpret_cast<uintptr_t>(__user_stack_start);
         p < reinterpret_cast<uintptr_t>(__user_stack_end);
         p += 0x1000ull) {
        setUserPage(reinterpret_cast<void*>(p), true, false);
    }

    flushTlb();

    serialWrite("TRILLION_MICROKERNEL_ENTER_USER\n");
    enterUserMode();
}
