#ifndef ROCKET_UEFI_TYPES_H
#define ROCKET_UEFI_TYPES_H

#include <stdint.h>
#include <stddef.h>

typedef uint8_t  EFI_UINT8;
typedef uint16_t EFI_UINT16;
typedef uint32_t EFI_UINT32;
typedef uint64_t EFI_UINT64;

typedef uint64_t EFI_STATUS;
typedef void *EFI_HANDLE;

typedef uint16_t CHAR16;

#define EFI_SUCCESS 0

#endif