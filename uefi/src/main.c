#include <uefi/kernel.h>

static CHAR16 message[] = {
    'R', 'o', 'c', 'k', 'e', 't', ' ', 'U', 'E', 'F', 'I',
    ' ', 'B', 'o', 'o', 't', 'l', 'o', 'a', 'd', 'e', 'r',
    '\r', '\n', 0
};

EFI_STATUS efi_main(
    EFI_HANDLE image_handle,
    void *system_table
) {
    if (system_table == NULL) {
        return EFI_NOT_READY;
    }

    EFI_SYSTEM_TABLE *table = (EFI_SYSTEM_TABLE *)system_table;
    if (table->ConOut == NULL || table->BootServices == NULL) {
        return EFI_NOT_READY;
    }

    EFI_STATUS status = table->ConOut->ClearScreen(table->ConOut);
    if (status != EFI_SUCCESS) {
        return status;
    }

    status = table->ConOut->OutputString(table->ConOut, message);
    if (status != EFI_SUCCESS) {
        return status;
    }

    return efi_load_and_start_kernel(image_handle, table);
}