CC := clang
LINKER := clang

# The UEFI loads PE binaries
TARGET_TRIPLE := x86_64-unknown-windows

CFLAGS := --target=$(TARGET_TRIPLE) \
	-std=gnu23 \
    -ffreestanding \
    -fshort-wchar \
    -mno-red-zone \
    -fno-stack-protector \
    -mno-stack-arg-probe

CPPFLAGS := -I include

ASMFLAGS := -I include -f win64

LINKERFLAGS := --target=$(TARGET_TRIPLE) \
    -nostdlib \
    -Wl,-entry:efi_main \
    -Wl,-subsystem:efi_application \
    -fuse-ld=lld

# Each clang invocation writes a JSON fragment next to its object file.
# Deferred expansion (=) so that $@ is resolved inside each recipe
COMPILATION_DATABASE_FLAGS = -MJ $(@:.o=.json)

C_SOURCES := $(shell find src -name '*.c')
ASM_SOURCES := $(shell find src -name '*.asm')

C_OBJECTS := $(patsubst src/%.c,build/%.c.o,$(C_SOURCES))
ASM_OBJECTS := $(patsubst src/%.asm,build/%.asm.o,$(ASM_SOURCES))
OBJECTS := $(C_OBJECTS) $(ASM_OBJECTS)

# Only objects built by clang produce a fragment (assembly does not)
CLANG_OBJECTS := $(C_OBJECTS)
JSON_FRAGMENTS := $(CLANG_OBJECTS:.o=.json)

TARGET := build//BOOTX64.EFI
COMPILE_COMMANDS := build/compile_commands.json

all: $(TARGET) $(COMPILE_COMMANDS)

$(TARGET): $(OBJECTS)
	@mkdir -p $(@D)
	$(LINKER) $(LINKERFLAGS) -o $@ $^

$(COMPILE_COMMANDS): $(CLANG_OBJECTS)
	@mkdir -p $(@D)
	@echo '[' > $@
	@cat $(JSON_FRAGMENTS) | sed '$$ s/,$$//' >> $@
	@echo ']' >> $@

build/%.c.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(COMPILATION_DATABASE_FLAGS) -c -o $@ $<

build/%.asm.o: src/%.asm
	@mkdir -p $(@D)
	$(ASM) $(ASMFLAGS) -o $@ $<

clean:
	rm -rf build

FAT_IMAGE := build/fat.img

# Create a bootable FAT32 image.
# Run in qemu:
# qemu-system-x86_64 -bios /usr/share/ovmf/OVMF.fd -drive format=raw,file=fat.img
fat-image:
	dd if=/dev/zero of=$(FAT_IMAGE) bs=1k count=1440
	mformat -i $(FAT_IMAGE) -f 1440 ::
	mmd -i $(FAT_IMAGE) ::/EFI
	mmd -i $(FAT_IMAGE) ::/EFI/BOOT
	mcopy -i $(FAT_IMAGE) $(TARGET) ::/EFI/BOOT

.PHONY: all clean fat-image