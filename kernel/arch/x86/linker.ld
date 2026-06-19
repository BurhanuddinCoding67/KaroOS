/* Karo OS x86 Kernel Linker Script */

ENTRY(_start)

SECTIONS
{
    /* Kernel starts at 1MB mark */
    . = 0x100000;
    
    /* Kernel code section */
    .text ALIGN(0x1000) : {
        *(.text*)
        *(.rodata*)
    }
    
    /* Kernel data section */
    .data ALIGN(0x1000) : {
        *(.data*)
    }
    
    /* BSS section (uninitialized data) */
    .bss ALIGN(0x1000) : {
        *(COMMON)
        *(.bss*)
    }
    
    /* Kernel symbols */
    .symtab : { *(.symtab) }
    .strtab : { *(.strtab) }
    .shstrtab : { *(.shstrtab) }
}
