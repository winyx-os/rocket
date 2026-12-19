#include <uefi/types.h>

static CHAR16 prompt[] = {
    'P', 'r', 'e', 's', 's', ' ', 'a', 'n', 'y', ' ',
    'k', 'e', 'y', ' ', 't', 'o', ' ', 'r', 'e', 't', 'u', 'r', 'n',
    '.', '.', '.', '\r', '\n', 0
};
static CHAR16 message[] = {
    'R', 'o', 'c', 'k', 'e', 't', '\r', '\n', 0
};

EFI_STATUS efi_main(
    EFI_HANDLE image_handle,
    void *system_table
) {
    (void)image_handle;

    EFI_SYSTEM_TABLE *table = system_table;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *console = table->ConOut;

    if (console == NULL || table->ConIn == NULL || table->BootServices == NULL) {
        return EFI_SUCCESS;
    }

    EFI_STATUS status = console->ClearScreen(console);
    if (status != EFI_SUCCESS) {
        return status;
    }

    status = console->OutputString(console, message);
    if (status != EFI_SUCCESS) {
        return status;
    }

    status = console->OutputString(console, prompt);
    if (status != EFI_SUCCESS) {
        return status;
    }

    EFI_EVENT event = table->ConIn->WaitForKey;
    EFI_UINTN event_index;

    return table->BootServices->WaitForEvent(1, &event, &event_index);
}