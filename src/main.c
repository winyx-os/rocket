#include <uefi/types.h>

EFI_STATUS efi_main(
    EFI_HANDLE image_handle,
    void *system_table
) {
    (void)image_handle;

    EFI_SYSTEM_TABLE *table = system_table;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *console = table->ConOut;
    CHAR16 message[] = {
        'R', 'o', 'c', 'k', 'e', 't', '\r', '\n', 0
    };

    if (console == NULL) {
        return EFI_SUCCESS;
    }

    console->ClearScreen(console);
    console->OutputString(console, message);

    return EFI_SUCCESS;
}