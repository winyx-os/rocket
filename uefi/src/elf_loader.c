#include <uefi/kernel.h>

#define ELF_ET_EXEC 2
#define ELF_EM_X86_64 62
#define ELF_PT_LOAD 1
#define ELF_PT_DYNAMIC 2
#define ELF_PT_INTERP 3
#define ELF_PT_TLS 7
#define ELF_PF_EXECUTE 1
#define EFI_PAGE_SIZE 4096

typedef struct __attribute__((packed)) ELF64_HEADER {
    EFI_UINT8 Ident[16];
    EFI_UINT16 Type;
    EFI_UINT16 Machine;
    EFI_UINT32 Version;
    EFI_UINT64 Entry;
    EFI_UINT64 ProgramHeaderOffset;
    EFI_UINT64 SectionHeaderOffset;
    EFI_UINT32 Flags;
    EFI_UINT16 HeaderSize;
    EFI_UINT16 ProgramHeaderSize;
    EFI_UINT16 ProgramHeaderCount;
    EFI_UINT16 SectionHeaderSize;
    EFI_UINT16 SectionHeaderCount;
    EFI_UINT16 SectionNameIndex;
} ELF64_HEADER;

typedef struct __attribute__((packed)) ELF64_PROGRAM_HEADER {
    EFI_UINT32 Type;
    EFI_UINT32 Flags;
    EFI_UINT64 Offset;
    EFI_UINT64 VirtualAddress;
    EFI_UINT64 PhysicalAddress;
    EFI_UINT64 FileSize;
    EFI_UINT64 MemorySize;
    EFI_UINT64 Alignment;
} ELF64_PROGRAM_HEADER;

_Static_assert(sizeof(ELF64_HEADER) == 64, "ELF64 header size mismatch");
_Static_assert(sizeof(ELF64_PROGRAM_HEADER) == 56, "ELF64 program header size mismatch");
_Static_assert(sizeof(EFI_MEMORY_DESCRIPTOR) == 40, "UEFI memory descriptor size mismatch");

static EFI_GUID loaded_image_protocol_guid = {
    0x5B1B31A1, 0x9562, 0x11D2,
    { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }
};

static EFI_GUID simple_file_system_protocol_guid = {
    0x964E5B22, 0x6459, 0x11D2,
    { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }
};

static EFI_GUID file_info_guid = {
    0x09576E92, 0x6D3F, 0x11D2,
    { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }
};

static CHAR16 kernel_path[] = {
    '\\', 'E', 'F', 'I', '\\', 'B', 'O', 'O', 'T', '\\',
    'K', 'E', 'R', 'N', 'E', 'L', '.', 'E', 'L', 'F', 0
};

static CHAR16 open_error[] = {
    'U', 'n', 'a', 'b', 'l', 'e', ' ', 't', 'o', ' ',
    'o', 'p', 'e', 'n', ' ', 'K', 'E', 'R', 'N', 'E', 'L',
    '.', 'E', 'L', 'F', '.', '\r', '\n', 0
};

static CHAR16 invalid_kernel_error[] = {
    'I', 'n', 'v', 'a', 'l', 'i', 'd', ' ', 'o', 'r', ' ',
    'u', 'n', 's', 'u', 'p', 'p', 'o', 'r', 't', 'e', 'd',
    ' ', 'E', 'L', 'F', '6', '4', ' ', 'k', 'e', 'r', 'n',
    'e', 'l', '.', '\r', '\n', 0
};

static CHAR16 load_error[] = {
    'U', 'n', 'a', 'b', 'l', 'e', ' ', 't', 'o', ' ',
    'l', 'o', 'a', 'd', ' ', 'k', 'e', 'r', 'n', 'e', 'l',
    ' ', 'i', 'n', 't', 'o', ' ', 'm', 'e', 'm', 'o', 'r',
    'y', '.', '\r', '\n', 0
};

static CHAR16 exit_error[] = {
    'U', 'n', 'a', 'b', 'l', 'e', ' ', 't', 'o', ' ',
    'l', 'e', 'a', 'v', 'e', ' ', 'U', 'E', 'F', 'I', ' ',
    'b', 'o', 'o', 't', ' ', 's', 'e', 'r', 'v', 'i', 'c',
    'e', 's', '.', '\r', '\n', 0
};

static int range_fits(
    EFI_UINT64 offset,
    EFI_UINT64 size,
    EFI_UINT64 total
) {
    return offset <= total && size <= total - offset;
}

static int add_overflows(EFI_UINT64 left, EFI_UINT64 right) {
    return right > UINT64_MAX - left;
}

static EFI_STATUS read_kernel_file(
    EFI_HANDLE image_handle,
    EFI_SYSTEM_TABLE *table,
    void **file_data,
    EFI_UINTN *file_size
) {
    EFI_LOADED_IMAGE_PROTOCOL *loaded_image = NULL;
    EFI_SIMPLE_FILE_SYSTEM_PROTOCOL *file_system = NULL;
    EFI_FILE_PROTOCOL *root = NULL;
    EFI_FILE_PROTOCOL *file = NULL;
    void *info_buffer = NULL;
    void *contents = NULL;
    EFI_UINTN info_size = 0;
    EFI_STATUS status;

    status = table->BootServices->HandleProtocol(
        image_handle,
        &loaded_image_protocol_guid,
        (void **)&loaded_image
    );
    if (status != EFI_SUCCESS || loaded_image == NULL) {
        return status == EFI_SUCCESS ? EFI_NOT_FOUND : status;
    }

    status = table->BootServices->HandleProtocol(
        loaded_image->DeviceHandle,
        &simple_file_system_protocol_guid,
        (void **)&file_system
    );
    if (status != EFI_SUCCESS || file_system == NULL) {
        return status == EFI_SUCCESS ? EFI_NOT_FOUND : status;
    }

    status = file_system->OpenVolume(file_system, &root);
    if (status != EFI_SUCCESS) {
        return status;
    }

    status = root->Open(
        root,
        &file,
        kernel_path,
        EFI_FILE_MODE_READ,
        0
    );
    if (status != EFI_SUCCESS) {
        root->Close(root);
        return status;
    }

    status = file->GetInfo(file, &file_info_guid, &info_size, NULL);
    if (status != EFI_BUFFER_TOO_SMALL || info_size < sizeof(EFI_FILE_INFO_HEADER)) {
        status = status == EFI_SUCCESS ? EFI_LOAD_ERROR : status;
        goto cleanup;
    }

    status = table->BootServices->AllocatePool(
        EFI_LOADER_DATA,
        info_size,
        &info_buffer
    );
    if (status != EFI_SUCCESS) {
        goto cleanup;
    }

    status = file->GetInfo(file, &file_info_guid, &info_size, info_buffer);
    if (status != EFI_SUCCESS) {
        goto cleanup;
    }

    EFI_UINT64 image_size = ((EFI_FILE_INFO_HEADER *)info_buffer)->FileSize;
    if (image_size == 0 || image_size > UINTPTR_MAX) {
        status = EFI_LOAD_ERROR;
        goto cleanup;
    }

    status = table->BootServices->AllocatePool(
        EFI_LOADER_DATA,
        (EFI_UINTN)image_size,
        &contents
    );
    if (status != EFI_SUCCESS) {
        goto cleanup;
    }

    EFI_UINTN total_read = 0;
    while (total_read < image_size) {
        EFI_UINTN chunk_size = (EFI_UINTN)(image_size - total_read);
        if (chunk_size > 1024 * 1024) {
            chunk_size = 1024 * 1024;
        }

        status = file->Read(
            file,
            &chunk_size,
            (EFI_UINT8 *)contents + total_read
        );
        if (status != EFI_SUCCESS ||
            chunk_size == 0 ||
            chunk_size > image_size - total_read) {
            status = status == EFI_SUCCESS ? EFI_END_OF_FILE : status;
            goto cleanup;
        }

        total_read += chunk_size;
    }

    *file_data = contents;
    *file_size = (EFI_UINTN)image_size;
    contents = NULL;
    status = EFI_SUCCESS;

cleanup:
    if (contents != NULL) {
        table->BootServices->FreePool(contents);
    }
    if (info_buffer != NULL) {
        table->BootServices->FreePool(info_buffer);
    }
    file->Close(file);
    root->Close(root);
    return status;
}

static int valid_program_header(
    const ELF64_PROGRAM_HEADER *program,
    EFI_UINTN file_size
) {
    if (program->Type != ELF_PT_LOAD) {
        return 1;
    }

    if (program->VirtualAddress != program->PhysicalAddress ||
        program->FileSize > program->MemorySize ||
        !range_fits(program->Offset, program->FileSize, file_size) ||
        (program->PhysicalAddress & (EFI_PAGE_SIZE - 1)) != 0 ||
        add_overflows(program->PhysicalAddress, program->MemorySize) ||
        program->PhysicalAddress + program->MemorySize > UINTPTR_MAX) {
        return 0;
    }

    if (program->Alignment > 1) {
        if ((program->Alignment & (program->Alignment - 1)) != 0 ||
            ((program->VirtualAddress - program->Offset) &
             (program->Alignment - 1)) != 0) {
            return 0;
        }
    }

    EFI_UINT64 rounded_size = program->MemorySize;
    if (add_overflows(rounded_size, EFI_PAGE_SIZE - 1)) {
        return 0;
    }
    rounded_size = (rounded_size + EFI_PAGE_SIZE - 1) &
                   ~((EFI_UINT64)EFI_PAGE_SIZE - 1);

    return !add_overflows(program->PhysicalAddress, rounded_size);
}

static int valid_kernel(
    const void *file_data,
    EFI_UINTN file_size,
    const ELF64_HEADER **header_out
) {
    if (file_size < sizeof(ELF64_HEADER)) {
        return 0;
    }

    const ELF64_HEADER *header = file_data;
    if (header->Ident[0] != 0x7F ||
        header->Ident[1] != 'E' ||
        header->Ident[2] != 'L' ||
        header->Ident[3] != 'F' ||
        header->Ident[4] != 2 ||
        header->Ident[5] != 1 ||
        header->Ident[6] != 1 ||
        header->Type != ELF_ET_EXEC ||
        header->Machine != ELF_EM_X86_64 ||
        header->Version != 1 ||
        header->HeaderSize != sizeof(ELF64_HEADER) ||
        header->ProgramHeaderSize != sizeof(ELF64_PROGRAM_HEADER) ||
        header->ProgramHeaderCount == 0 ||
        !range_fits(
            header->ProgramHeaderOffset,
            (EFI_UINT64)header->ProgramHeaderCount * sizeof(ELF64_PROGRAM_HEADER),
            file_size
        )) {
        return 0;
    }

    const ELF64_PROGRAM_HEADER *programs =
        (const ELF64_PROGRAM_HEADER *)((const EFI_UINT8 *)file_data +
                                      header->ProgramHeaderOffset);
    int has_loadable_segment = 0;
    int entry_is_executable = 0;

    for (EFI_UINTN i = 0; i < header->ProgramHeaderCount; ++i) {
        const ELF64_PROGRAM_HEADER *program = &programs[i];
        if (program->Type == ELF_PT_DYNAMIC ||
            program->Type == ELF_PT_INTERP ||
            program->Type == ELF_PT_TLS) {
            return 0;
        }
        if (program->Type != ELF_PT_LOAD) {
            continue;
        }

        if (!valid_program_header(program, file_size)) {
            return 0;
        }
        if (program->MemorySize == 0) {
            continue;
        }

        EFI_UINT64 program_size =
            (program->MemorySize + EFI_PAGE_SIZE - 1) &
            ~((EFI_UINT64)EFI_PAGE_SIZE - 1);
        EFI_UINT64 program_end = program->PhysicalAddress + program_size;
        for (EFI_UINTN j = 0; j < i; ++j) {
            const ELF64_PROGRAM_HEADER *previous = &programs[j];
            if (previous->Type != ELF_PT_LOAD || previous->MemorySize == 0) {
                continue;
            }

            EFI_UINT64 previous_size =
                (previous->MemorySize + EFI_PAGE_SIZE - 1) &
                ~((EFI_UINT64)EFI_PAGE_SIZE - 1);
            EFI_UINT64 previous_end = previous->PhysicalAddress + previous_size;
            if (program->PhysicalAddress < previous_end &&
                previous->PhysicalAddress < program_end) {
                return 0;
            }
        }

        has_loadable_segment = 1;
        if ((program->Flags & ELF_PF_EXECUTE) != 0 &&
            header->Entry >= program->PhysicalAddress &&
            header->Entry < program->PhysicalAddress + program->MemorySize) {
            entry_is_executable = 1;
        }
    }

    if (!has_loadable_segment || !entry_is_executable) {
        return 0;
    }

    *header_out = header;
    return 1;
}

static void free_kernel_segments(
    EFI_SYSTEM_TABLE *table,
    const void *file_data,
    const ELF64_HEADER *header
) {
    const ELF64_PROGRAM_HEADER *programs =
        (const ELF64_PROGRAM_HEADER *)((const EFI_UINT8 *)file_data +
                                      header->ProgramHeaderOffset);

    for (EFI_UINTN i = 0; i < header->ProgramHeaderCount; ++i) {
        const ELF64_PROGRAM_HEADER *program = &programs[i];
        if (program->Type != ELF_PT_LOAD || program->MemorySize == 0) {
            continue;
        }

        EFI_UINT64 pages =
            ((program->MemorySize + EFI_PAGE_SIZE - 1) &
             ~((EFI_UINT64)EFI_PAGE_SIZE - 1)) / EFI_PAGE_SIZE;
        table->BootServices->FreePages(program->PhysicalAddress, pages);
    }
}

static EFI_STATUS load_segments(
    EFI_SYSTEM_TABLE *table,
    const void *file_data,
    const ELF64_HEADER *header
) {
    const ELF64_PROGRAM_HEADER *programs =
        (const ELF64_PROGRAM_HEADER *)((const EFI_UINT8 *)file_data +
                                      header->ProgramHeaderOffset);

    for (EFI_UINTN i = 0; i < header->ProgramHeaderCount; ++i) {
        const ELF64_PROGRAM_HEADER *program = &programs[i];
        if (program->Type != ELF_PT_LOAD || program->MemorySize == 0) {
            continue;
        }

        EFI_UINT64 pages =
            ((program->MemorySize + EFI_PAGE_SIZE - 1) &
             ~((EFI_UINT64)EFI_PAGE_SIZE - 1)) / EFI_PAGE_SIZE;
        EFI_UINT64 address = program->PhysicalAddress;
        EFI_STATUS status = table->BootServices->AllocatePages(
            EFI_ALLOCATE_ADDRESS,
            EFI_LOADER_DATA,
            pages,
            &address
        );
        if (status != EFI_SUCCESS) {
            for (EFI_UINTN j = 0; j < i; ++j) {
                const ELF64_PROGRAM_HEADER *previous = &programs[j];
                if (previous->Type == ELF_PT_LOAD && previous->MemorySize != 0) {
                    EFI_UINT64 previous_pages =
                        ((previous->MemorySize + EFI_PAGE_SIZE - 1) &
                         ~((EFI_UINT64)EFI_PAGE_SIZE - 1)) / EFI_PAGE_SIZE;
                    table->BootServices->FreePages(
                        previous->PhysicalAddress,
                        previous_pages
                    );
                }
            }
            return status;
        }

        EFI_UINT8 *destination = (EFI_UINT8 *)(uintptr_t)address;
        for (EFI_UINT64 byte = 0; byte < program->MemorySize; ++byte) {
            destination[byte] = 0;
        }
        for (EFI_UINT64 byte = 0; byte < program->FileSize; ++byte) {
            destination[byte] = ((const EFI_UINT8 *)file_data)[program->Offset + byte];
        }
    }

    return EFI_SUCCESS;
}

static EFI_STATUS leave_boot_services(
    EFI_HANDLE image_handle,
    EFI_SYSTEM_TABLE *table,
    ROCKET_BOOT_INFO *boot_info
) {
    EFI_UINTN map_size = 0;
    EFI_UINTN map_key = 0;
    EFI_UINTN descriptor_size = 0;
    EFI_UINT32 descriptor_version = 0;
    EFI_STATUS status = table->BootServices->GetMemoryMap(
        &map_size,
        NULL,
        &map_key,
        &descriptor_size,
        &descriptor_version
    );
    if (status != EFI_BUFFER_TOO_SMALL || descriptor_size == 0 ||
        descriptor_size > (UINTPTR_MAX - map_size) / 16) {
        return status == EFI_SUCCESS ? EFI_LOAD_ERROR : status;
    }

    EFI_UINTN capacity = map_size + descriptor_size * 16;
    void *map_buffer = NULL;

    for (;;) {
        status = table->BootServices->AllocatePool(
            EFI_LOADER_DATA,
            capacity,
            &map_buffer
        );
        if (status != EFI_SUCCESS) {
            return status;
        }

        for (;;) {
            map_size = capacity;
            status = table->BootServices->GetMemoryMap(
                &map_size,
                (EFI_MEMORY_DESCRIPTOR *)map_buffer,
                &map_key,
                &descriptor_size,
                &descriptor_version
            );
            if (status == EFI_BUFFER_TOO_SMALL) {
                table->BootServices->FreePool(map_buffer);
                map_buffer = NULL;
                if (descriptor_size == 0 ||
                    descriptor_size > (UINTPTR_MAX - map_size) / 16) {
                    return EFI_LOAD_ERROR;
                }
                capacity = map_size + descriptor_size * 16;
                break;
            }
            if (status != EFI_SUCCESS) {
                table->BootServices->FreePool(map_buffer);
                return status;
            }
            if (descriptor_size < sizeof(EFI_MEMORY_DESCRIPTOR) ||
                map_size == 0 ||
                map_size % descriptor_size != 0) {
                table->BootServices->FreePool(map_buffer);
                return EFI_LOAD_ERROR;
            }

            boot_info->MemoryMap = map_buffer;
            boot_info->MemoryMapSize = map_size;
            boot_info->DescriptorSize = descriptor_size;
            boot_info->DescriptorVersion = descriptor_version;

            status = table->BootServices->ExitBootServices(image_handle, map_key);
            if (status == EFI_SUCCESS) {
                return EFI_SUCCESS;
            }
            if (status != EFI_INVALID_PARAMETER) {
                table->BootServices->FreePool(map_buffer);
                return status;
            }
        }
    }
}

__attribute__((naked, noreturn))
static void efi_enter_kernel(void *entry, void *boot_info, void *stack_top) {
    __asm__(
        "mov %rcx, %rax\n"
        "mov %rdx, %rdi\n"
        "mov %r8, %rsp\n"
        "and $-16, %rsp\n"
        "cli\n"
        "cld\n"
        "call *%rax\n"
        "1:\n"
        "hlt\n"
        "jmp 1b\n"
    );
}

EFI_STATUS efi_load_and_start_kernel(
    EFI_HANDLE image_handle,
    EFI_SYSTEM_TABLE *system_table
) {
    if (system_table == NULL ||
        system_table->BootServices == NULL ||
        system_table->ConOut == NULL) {
        return EFI_NOT_READY;
    }

    void *file_data = NULL;
    EFI_UINTN file_size = 0;
    EFI_STATUS status = read_kernel_file(
        image_handle,
        system_table,
        &file_data,
        &file_size
    );
    if (status != EFI_SUCCESS) {
        system_table->ConOut->OutputString(system_table->ConOut, open_error);
        return status;
    }

    const ELF64_HEADER *header = NULL;
    if (!valid_kernel(file_data, file_size, &header)) {
        system_table->BootServices->FreePool(file_data);
        system_table->ConOut->OutputString(
            system_table->ConOut,
            invalid_kernel_error
        );
        return EFI_UNSUPPORTED;
    }

    status = load_segments(system_table, file_data, header);
    if (status != EFI_SUCCESS) {
        system_table->BootServices->FreePool(file_data);
        system_table->ConOut->OutputString(system_table->ConOut, load_error);
        return status;
    }

    EFI_UINT64 stack_base = 0;
    const EFI_UINTN stack_pages = 16;
    status = system_table->BootServices->AllocatePages(
        EFI_ALLOCATE_ANY_PAGES,
        EFI_LOADER_DATA,
        stack_pages,
        &stack_base
    );
    if (status != EFI_SUCCESS) {
        free_kernel_segments(system_table, file_data, header);
        system_table->BootServices->FreePool(file_data);
        system_table->ConOut->OutputString(system_table->ConOut, load_error);
        return status;
    }

    ROCKET_BOOT_INFO *boot_info = NULL;
    status = system_table->BootServices->AllocatePool(
        EFI_LOADER_DATA,
        sizeof(ROCKET_BOOT_INFO),
        (void **)&boot_info
    );
    if (status != EFI_SUCCESS) {
        system_table->BootServices->FreePages(stack_base, stack_pages);
        free_kernel_segments(system_table, file_data, header);
        system_table->BootServices->FreePool(file_data);
        system_table->ConOut->OutputString(system_table->ConOut, load_error);
        return status;
    }

    boot_info->Magic = ROCKET_BOOT_INFO_MAGIC;
    boot_info->Version = ROCKET_BOOT_INFO_VERSION;
    boot_info->DescriptorVersion = 0;
    boot_info->MemoryMapSize = 0;
    boot_info->DescriptorSize = 0;
    boot_info->MemoryMap = NULL;

    EFI_UINT64 entry = header->Entry;
    status = leave_boot_services(image_handle, system_table, boot_info);
    if (status != EFI_SUCCESS) {
        system_table->BootServices->FreePages(stack_base, stack_pages);
        free_kernel_segments(system_table, file_data, header);
        system_table->BootServices->FreePool(file_data);
        system_table->BootServices->FreePool(boot_info);
        system_table->ConOut->OutputString(system_table->ConOut, exit_error);
        return status;
    }

    efi_enter_kernel(
        (void *)(uintptr_t)entry,
        boot_info,
        (void *)(uintptr_t)(stack_base + stack_pages * EFI_PAGE_SIZE)
    );
}
