#ifndef ROCKET_UEFI_KERNEL_H
#define ROCKET_UEFI_KERNEL_H

#include <uefi/types.h>

#define ROCKET_BOOT_INFO_MAGIC 0x524F434B45544249
#define ROCKET_BOOT_INFO_VERSION 1

typedef struct ROCKET_BOOT_INFO {
    EFI_UINT64 Magic;
    EFI_UINT32 Version;
    EFI_UINT32 DescriptorVersion;
    EFI_UINTN MemoryMapSize;
    EFI_UINTN DescriptorSize;
    EFI_MEMORY_DESCRIPTOR *MemoryMap;
} ROCKET_BOOT_INFO;

EFI_STATUS efi_load_and_start_kernel(
    EFI_HANDLE image_handle,
    EFI_SYSTEM_TABLE *system_table
);

#endif
