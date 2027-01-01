CC := clang
LINKER := clang

TARGET_TRIPLE := x86_64-unknown-windows

CFLAGS := --target=$(TARGET_TRIPLE) \
	-std=gnu23 \
	-ffreestanding \
	-fshort-wchar \
	-mno-red-zone \
	-fno-stack-protector \
	-mno-stack-arg-probe

CPPFLAGS := -I include

LINKERFLAGS := --target=$(TARGET_TRIPLE) \
	-nostdlib \
	-Wl,-entry:efi_main \
	-Wl,-subsystem:efi_application \
	-fuse-ld=lld

COMPILATION_DATABASE_FLAGS = -MJ $(@:.o=.json)

C_SOURCES := $(shell find src -name '*.c')
C_OBJECTS := $(patsubst src/%.c,build/%.c.o,$(C_SOURCES))
JSON_FRAGMENTS := $(C_OBJECTS:.o=.json)

TARGET := build/BOOTX64.EFI
COMPILE_COMMANDS := build/compile_commands.json
KERNEL_TARGET := build/KERNEL.ELF

all: $(TARGET) $(COMPILE_COMMANDS)

$(TARGET): $(C_OBJECTS)
	@mkdir -p $(@D)
	$(LINKER) $(LINKERFLAGS) -o $@ $^

$(COMPILE_COMMANDS): $(C_OBJECTS)
	@mkdir -p $(@D)
	@echo '[' > $@
	@cat $(JSON_FRAGMENTS) | sed '$$ s/,$$//' >> $@
	@echo ']' >> $@

build/%.c.o: src/%.c
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(COMPILATION_DATABASE_FLAGS) -c -o $@ $<

$(KERNEL_TARGET): tests/boot_smoke_kernel.c include/uefi/kernel.h include/uefi/types.h
	@mkdir -p $(@D)
	$(CC) --target=x86_64-unknown-none-elf -std=gnu23 -ffreestanding \
		-fno-stack-protector -fno-pic -fno-pie -fno-unwind-tables \
		-fno-asynchronous-unwind-tables -mno-red-zone -I include -nostdlib -static \
		-fuse-ld=lld -Wl,-Ttext,0x100000 -Wl,-e,kernel_main -Wl,-no-pie \
		-Wl,--build-id=none -Wl,-z,max-page-size=0x1000 \
		-Wl,-z,separate-code -o $@ $<

smoke-kernel: $(KERNEL_TARGET)

clean:
	rm -rf build

FAT_IMAGE := build/fat.img

# Create a bootable FAT12 image containing the UEFI loader and smoke-test kernel.
# Run in qemu:
# qemu-system-x86_64 -bios /usr/share/ovmf/OVMF.fd -drive format=raw,file=build/fat.img
fat-image: $(TARGET) $(KERNEL_TARGET)
	dd if=/dev/zero of=$(FAT_IMAGE) bs=1k count=1440
	mformat -i $(FAT_IMAGE) -f 1440 ::
	mmd -i $(FAT_IMAGE) ::/EFI
	mmd -i $(FAT_IMAGE) ::/EFI/BOOT
	mcopy -i $(FAT_IMAGE) $(TARGET) ::/EFI/BOOT
	mcopy -i $(FAT_IMAGE) $(KERNEL_TARGET) ::/EFI/BOOT

.PHONY: all clean fat-image smoke-kernel