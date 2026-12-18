MAKEFLAGS += --no-print-directory

QEMU := qemu-system-x86_64

all: image

bios:
	$(MAKE) -C bios

image: bios
# Create a 1.44MB floppy image
	dd if=/dev/zero of=winyx_os.img bs=512 count=2880
	dd if=bios/bootsector/floppy.bin of=winyx_os.img seek=0 conv=notrunc
	dd if=bios/stage2/build/stage2.bin of=winyx_os.img seek=1 conv=notrunc

clean: clean-bios

clean-bios:
	$(MAKE) -C bios clean

run-qemu-bios:
	$(QEMU) -drive format=raw,file=winyx_os.img

.PHONY: all clean \
	bios clean-bios \
	image \
	run-qemu-bios