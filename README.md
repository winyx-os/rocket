# Rocket

Rocket contains separate BIOS and UEFI bootloader implementations:

- [UEFI bootloader, build instructions, and architecture](./uefi/README.md)
- [BIOS bootloader sources](./bios/)

Build the UEFI implementation from the repository root with:

```sh
make
```

To create a bootable UEFI image, run:

```sh
make -C uefi fat-image
```

The UEFI sources, headers, tests, documentation, build rules, and generated
artifacts are kept in `uefi/`. BIOS-related files are kept in `bios/`.
