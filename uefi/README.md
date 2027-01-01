# Rocket UEFI

This directory contains Rocket's UEFI bootloader, kernel handoff, and build tools.

## Build

Build the UEFI application with:

```sh
make -C uefi
```

Create a bootable UEFI FAT image containing Rocket and the smoke-test ELF64
x86-64 kernel with:

```sh
make -C uefi fat-image
```

The resulting image is `uefi/build/fat.img`; its EFI files are at
`\EFI\BOOT\BOOTX64.EFI` and `\EFI\BOOT\KERNEL.ELF`. To use another compatible
kernel, put it at `uefi/build/KERNEL.ELF` before running `make -C uefi fat-image`.

To build only the small kernel that checks the boot handoff:

```sh
make -C uefi smoke-kernel
```

The kernel entry ABI and `ROCKET_BOOT_INFO` structure are described in
[the UEFI architecture overview](./ARCHITECTURE.md).