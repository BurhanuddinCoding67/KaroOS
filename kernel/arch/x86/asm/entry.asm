; KaroOS Kernel Entry Point (x86_64 Long Mode)
[BITS 64]
[EXTERN kmain]
global _start
_start:
    mov rsp, kernel_stack_top
    call kmain
    hlt
section .bss
    resb 16384
kernel_stack_top:
