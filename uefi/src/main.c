#include <stdint.h>

typedef void* EFI_HANDLE;
typedef uint64_t EFI_STATUS;

constexpr int EFI_SUCCESS = 0;

EFI_STATUS efi_main(EFI_HANDLE image_handle,void *system_table)
{
    (void)image_handle;
    (void)system_table;

    return EFI_SUCCESS;
}