; Karo OS Boot Assembly - x86-64 NASM
; This file serves as a minimal boot stub for GRUB

bits 64
section .text
    global _start
    extern kernel_main

_start:
    ; Stack is already set up by bootloader
    ; Call kernel main
    call kernel_main
    
    ; If we return, halt
    cli
    hlt
    jmp _start

section .data
    ; Boot message
    boot_msg: db "Booting Karo OS...", 0

section .bss
    ; BSS section for uninitialized data
    align 4096
