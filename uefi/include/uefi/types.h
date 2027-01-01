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
typedef void *EFI_EVENT;
typedef uintptr_t EFI_UINTN;

typedef uint16_t CHAR16;
typedef int32_t EFI_INT32;

#define EFI_SUCCESS 0
#define EFI_LOAD_ERROR 0x8000000000000001
#define EFI_INVALID_PARAMETER 0x8000000000000002
#define EFI_UNSUPPORTED 0x8000000000000003
#define EFI_BUFFER_TOO_SMALL 0x8000000000000005
#define EFI_NOT_READY 0x8000000000000067
#define EFI_NOT_FOUND 0x800000000000000E
#define EFI_OUT_OF_RESOURCES 0x8000000000000009
#define EFI_END_OF_FILE 0x800000000000001F

#define EFI_ALLOCATE_ANY_PAGES 0
#define EFI_ALLOCATE_ADDRESS 2
#define EFI_LOADER_DATA 2
#define EFI_FILE_MODE_READ 1

typedef struct EFI_TABLE_HEADER {
    uint64_t Signature;
    uint32_t Revision;
    uint32_t HeaderSize;
    uint32_t CRC32;
    uint32_t Reserved;
} EFI_TABLE_HEADER;

typedef struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL;
typedef struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL EFI_SIMPLE_TEXT_INPUT_PROTOCOL;
typedef struct EFI_SYSTEM_TABLE EFI_SYSTEM_TABLE;
typedef struct EFI_FILE_PROTOCOL EFI_FILE_PROTOCOL;
typedef struct EFI_MEMORY_DESCRIPTOR EFI_MEMORY_DESCRIPTOR;

typedef struct EFI_GUID {
    EFI_UINT32 Data1;
    EFI_UINT16 Data2;
    EFI_UINT16 Data3;
    EFI_UINT8 Data4[8];
} EFI_GUID;

typedef struct EFI_INPUT_KEY {
    EFI_UINT16 ScanCode;
    CHAR16 UnicodeChar;
} EFI_INPUT_KEY;

typedef EFI_STATUS (*EFI_TEXT_RESET)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    EFI_UINT8 ExtendedVerification
);

typedef EFI_STATUS (*EFI_TEXT_STRING)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    CHAR16 *String
);

typedef EFI_STATUS (*EFI_TEXT_TEST_STRING)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This,
    CHAR16 *String
);

typedef EFI_STATUS (*EFI_TEXT_CLEAR_SCREEN)(
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *This
);

typedef struct EFI_SIMPLE_TEXT_OUTPUT_MODE {
    EFI_INT32 MaxMode;
    EFI_INT32 Mode;
    EFI_INT32 Attribute;
    EFI_INT32 CursorColumn;
    EFI_INT32 CursorRow;
    EFI_UINT8 CursorVisible;
} EFI_SIMPLE_TEXT_OUTPUT_MODE;

struct EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL {
    EFI_TEXT_RESET Reset;
    EFI_TEXT_STRING OutputString;
    EFI_TEXT_TEST_STRING TestString;
    void *QueryMode;
    void *SetMode;
    void *SetAttribute;
    EFI_TEXT_CLEAR_SCREEN ClearScreen;
    void *SetCursorPosition;
    void *EnableCursor;
    EFI_SIMPLE_TEXT_OUTPUT_MODE *Mode;
};

typedef EFI_STATUS (*EFI_TEXT_READ_KEY)(
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,
    EFI_INPUT_KEY *Key
);

typedef EFI_STATUS (*EFI_INPUT_RESET)(
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *This,
    EFI_UINT8 ExtendedVerification
);

struct EFI_SIMPLE_TEXT_INPUT_PROTOCOL {
    EFI_INPUT_RESET Reset;
    EFI_TEXT_READ_KEY ReadKeyStroke;
    EFI_EVENT WaitForKey;
};

typedef EFI_STATUS (*EFI_WAIT_FOR_EVENT)(
    EFI_UINTN NumberOfEvents,
    EFI_EVENT *Event,
    EFI_UINTN *Index
);

typedef EFI_STATUS (*EFI_ALLOCATE_PAGES)(
    EFI_UINT32 Type,
    EFI_UINT32 MemoryType,
    EFI_UINTN Pages,
    EFI_UINT64 *Memory
);

typedef EFI_STATUS (*EFI_FREE_PAGES)(
    EFI_UINT64 Memory,
    EFI_UINTN Pages
);

typedef EFI_STATUS (*EFI_GET_MEMORY_MAP)(
    EFI_UINTN *MemoryMapSize,
    EFI_MEMORY_DESCRIPTOR *MemoryMap,
    EFI_UINTN *MapKey,
    EFI_UINTN *DescriptorSize,
    EFI_UINT32 *DescriptorVersion
);

typedef EFI_STATUS (*EFI_ALLOCATE_POOL)(
    EFI_UINT32 PoolType,
    EFI_UINTN Size,
    void **Buffer
);

typedef EFI_STATUS (*EFI_FREE_POOL)(void *Buffer);
typedef EFI_STATUS (*EFI_HANDLE_PROTOCOL)(EFI_HANDLE Handle, EFI_GUID *Protocol, void **Interface);
typedef EFI_STATUS (*EFI_EXIT_BOOT_SERVICES)(EFI_HANDLE ImageHandle, EFI_UINTN MapKey);

typedef struct EFI_BOOT_SERVICES {
    EFI_TABLE_HEADER Hdr;
    void *RaiseTPL;
    void *RestoreTPL;
    EFI_ALLOCATE_PAGES AllocatePages;
    EFI_FREE_PAGES FreePages;
    EFI_GET_MEMORY_MAP GetMemoryMap;
    EFI_ALLOCATE_POOL AllocatePool;
    EFI_FREE_POOL FreePool;
    void *CreateEvent;
    void *SetTimer;
    EFI_WAIT_FOR_EVENT WaitForEvent;
    void *SignalEvent;
    void *CloseEvent;
    void *CheckEvent;
    void *InstallProtocolInterface;
    void *ReinstallProtocolInterface;
    void *UninstallProtocolInterface;
    EFI_HANDLE_PROTOCOL HandleProtocol;
    void *Reserved;
    void *RegisterProtocolNotify;
    void *LocateHandle;
    void *LocateDevicePath;
    void *InstallConfigurationTable;
    void *LoadImage;
    void *StartImage;
    void *Exit;
    void *UnloadImage;
    EFI_EXIT_BOOT_SERVICES ExitBootServices;
} EFI_BOOT_SERVICES;

typedef struct EFI_LOADED_IMAGE_PROTOCOL {
    EFI_UINT32 Revision;
    EFI_HANDLE ParentHandle;
    EFI_SYSTEM_TABLE *SystemTable;
    EFI_HANDLE DeviceHandle;
    void *FilePath;
    void *Reserved;
    EFI_UINT32 LoadOptionsSize;
    void *LoadOptions;
    void *ImageBase;
    EFI_UINT64 ImageSize;
    EFI_UINT32 ImageCodeType;
    EFI_UINT32 ImageDataType;
    void *Unload;
} EFI_LOADED_IMAGE_PROTOCOL;

typedef EFI_STATUS (*EFI_FILE_OPEN)(
    EFI_FILE_PROTOCOL *This,
    EFI_FILE_PROTOCOL **NewHandle,
    CHAR16 *FileName,
    EFI_UINT64 OpenMode,
    EFI_UINT64 Attributes
);

typedef EFI_STATUS (*EFI_FILE_CLOSE)(EFI_FILE_PROTOCOL *This);

typedef EFI_STATUS (*EFI_FILE_READ)(
    EFI_FILE_PROTOCOL *This,
    EFI_UINTN *BufferSize,
    void *Buffer
);

typedef EFI_STATUS (*EFI_FILE_GET_INFO)(
    EFI_FILE_PROTOCOL *This,
    EFI_GUID *InformationType,
    EFI_UINTN *BufferSize,
    void *Buffer
);

struct EFI_FILE_PROTOCOL {
    EFI_UINT64 Revision;
    EFI_FILE_OPEN Open;
    EFI_FILE_CLOSE Close;
    void *Delete;
    EFI_FILE_READ Read;
    void *Write;
    void *GetPosition;
    void *SetPosition;
    EFI_FILE_GET_INFO GetInfo;
};

typedef EFI_STATUS (*EFI_SIMPLE_FILE_SYSTEM_OPEN_VOLUME)(
    void *This,
    EFI_FILE_PROTOCOL **Root
);

typedef struct EFI_SIMPLE_FILE_SYSTEM_PROTOCOL {
    EFI_UINT64 Revision;
    EFI_SIMPLE_FILE_SYSTEM_OPEN_VOLUME OpenVolume;
} EFI_SIMPLE_FILE_SYSTEM_PROTOCOL;

typedef struct EFI_FILE_INFO_HEADER {
    EFI_UINT64 Size;
    EFI_UINT64 FileSize;
    EFI_UINT64 PhysicalSize;
} EFI_FILE_INFO_HEADER;

struct EFI_MEMORY_DESCRIPTOR {
    EFI_UINT32 Type;
    EFI_UINT32 Padding;
    EFI_UINT64 PhysicalStart;
    EFI_UINT64 VirtualStart;
    EFI_UINT64 NumberOfPages;
    EFI_UINT64 Attribute;
};

struct EFI_SYSTEM_TABLE {
    EFI_TABLE_HEADER Hdr;
    CHAR16 *FirmwareVendor;
    EFI_UINT32 FirmwareRevision;
    EFI_HANDLE ConsoleInHandle;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL *ConIn;
    EFI_HANDLE ConsoleOutHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *ConOut;
    EFI_HANDLE StandardErrorHandle;
    EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL *StdErr;
    void *RuntimeServices;
    EFI_BOOT_SERVICES *BootServices;
};

#endif