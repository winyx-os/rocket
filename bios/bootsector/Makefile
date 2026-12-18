all: floppy.bin

floppy.bin: floppy.asm
	nasm -f bin -o floppy.bin floppy.asm

clean:
	rm -rf *.bin

.PHONY: all clean