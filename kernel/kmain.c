/* KaroOS Kernel Main — called from ASM entry after long mode */
#include "kernel.h"
#include "mm/memory.h"
#include "drivers/display/display.h"
#include "process/process.h"

void kmain(void) {
    display_init();
    display_print("[Karo OS] Kernel loaded\n");
    memory_init();
    process_init();
    /* TODO: gui_init(); */
    for (;;) { __asm__ volatile("hlt"); }
}
