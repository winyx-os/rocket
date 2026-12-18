#include <uefi/types.h>

EFI_STATUS efi_main(
    EFI_HANDLE image_handle,
    void *system_table
) {
    (void)image_handle;
    (void)system_table;

    return EFI_SUCCESS;
}