; KaroOS Bootloader — Stage 1
; x86 real mode entry, loaded by BIOS at 0x7C00
[BITS 16]
[ORG 0x7C00]

_start:
    cli
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7C00
    sti
    mov si, msg_boot
    call print_string
    ; TODO: Load Stage 2 -> Protected Mode -> Long Mode -> Kernel
    jmp $

msg_boot db "Karo OS Bootloader v1", 13, 10, 0

print_string:
    lodsb
    or al, al
    jz .done
    mov ah, 0x0E
    int 0x10
    jmp print_string
.done:
    ret

times 510-($-$$) db 0
dw 0xAA55
