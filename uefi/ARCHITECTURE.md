# UEFI architecture

The UEFI loader reads `\EFI\BOOT\KERNEL.ELF` from the same volume as `BOOTX64.EFI`.
It accepts ELF64 little-endian x86-64 `ET_EXEC` files with non-overlapping,
page-aligned `PT_LOAD` segments whose virtual and physical addresses match. The
kernel must be statically linked and must not require an interpreter, dynamic
relocations, or TLS. After loading the segments, Rocket exits UEFI boot services
and calls the executable entry point using the System V x86-64 ABI. The entry
point receives a pointer to `ROCKET_BOOT_INFO`, which contains the UEFI memory
map and the descriptor stride/version. Rocket supplies a 64 KiB stack, disables
interrupts, and clears the direction flag before calling the kernel.

The entry point is called under the firmware's current address mapping, so the
kernel load addresses must be identity-mapped. The kernel must establish any
page tables and processor state it needs. It must not return to the bootloader or
call UEFI boot services after entry.