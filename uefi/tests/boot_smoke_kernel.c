#include <uefi/kernel.h>

static void debug_write(const char *text) {
    while (*text != 0) {
        __asm__ volatile(
            "outb %0, %1"
            :
            : "a"(*text), "Nd"((EFI_UINT16)0xE9)
        );
        ++text;
    }
}

__attribute__((noreturn))
static void finish(EFI_UINT32 code) {
    __asm__ volatile(
        "outl %0, %w1"
        :
        : "a"(code), "Nd"((EFI_UINT16)0xF4)
    );
    for (;;) {
        __asm__ volatile("hlt");
    }
}

__attribute__((noreturn))
void kernel_main(ROCKET_BOOT_INFO *boot_info) {
    if (boot_info == NULL ||
        boot_info->Magic != ROCKET_BOOT_INFO_MAGIC ||
        boot_info->Version != ROCKET_BOOT_INFO_VERSION ||
        boot_info->MemoryMap == NULL ||
        boot_info->DescriptorSize < sizeof(EFI_MEMORY_DESCRIPTOR) ||
        boot_info->MemoryMapSize == 0 ||
        boot_info->MemoryMapSize % boot_info->DescriptorSize != 0) {
        debug_write("BOOT_INFO_INVALID\r\n");
        finish(0x11);
    }

    debug_write("KERNEL_OK\r\n");
    finish(0x10);
}
