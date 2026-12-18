NASM := nasm

NASMFLAGS := -f bin -i include

SOURCES := $(shell find src -name '*.asm')
BINARIES := $(patsubst src/%.asm,build/%.bin,$(SOURCES))
TARGET := build/stage2.bin

all: $(TARGET)

$(TARGET): $(BINARIES)
	cat $^ > $@

build/%.bin: src/%.asm
	@mkdir -p $(@D)
	$(NASM) $(NASMFLAGS) -o $@ $<

clean:
	rm -rf build

.PHONY: all clean