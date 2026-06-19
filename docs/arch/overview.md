# Karo OS Architecture

## Layers (bottom to top)
1. **Bootloader** — x86 ASM, GRUB, loads kernel
2. **HAL** — Hardware Abstraction Layer (C)
3. **Kernel** — Memory, process, drivers, syscalls (C/ASM)
4. **LibC / LibC++** — Standard library
5. **GUI Layer** — Compositor, Window Manager, Widgets (C++)
6. **Applications** — Terminal, Browser, Settings, Editor, Store (C++)

## Boot Sequence
BIOS/UEFI → Stage1 Bootloader → GRUB → Kernel → init → GUI → Desktop

## Memory Map
- 0x00000000 – 0x000FFFFF : BIOS / Legacy
- 0x00100000 – 0x00FFFFFF : Kernel
- 0x01000000 +            : User space
