/* Karo OS Multiboot Header - x86-64 Assembly (AT&T syntax)
   This code must be linked first in the kernel binary
   It provides the multiboot information structure for GRUB */

.code32
.section .multiboot_header
.align 4

/* Multiboot magic number */
.long 0x1BADB002
/* Multiboot flags */
.long 0x00000003
/* Checksum */
.long -(0x1BADB002 + 0x00000003)
/* Header address */
.long 0x100000
/* Load address */
.long 0x100000
/* Load end address */
.long 0
/* BSS end address */
.long 0
/* Entry point */
.long _start

.section .text
.global _start
.extern kernel_main

_start:
    /* Save multiboot info pointer */
    movl $0x100000, %ebx
    
    /* Setup stack */
    movl $stack_top, %esp
    
    /* Clear EFLAGS */
    pushl $0
    popfl
    
    /* Call kernel main */
    call kernel_main
    
    /* Halt if we return */
    cli
    hlt
    jmp _start

.section .bss
.align 4096
    .skip 32768
stack_top:

.section .data
    boot_message: .asciz "Booting Karo OS...\n"

