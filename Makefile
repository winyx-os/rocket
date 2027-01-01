.PHONY: all uefi clean

all: uefi

uefi:
	$(MAKE) -C uefi

clean:
	$(MAKE) -C uefi clean