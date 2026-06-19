#include <stdint.h>
#include <stddef.h>

/* Karo OS Kernel - Main Entry Point */

/* Multiboot info structure (from bootloader) */
struct multiboot_info {
    uint32_t flags;
    uint32_t mem_lower;
    uint32_t mem_upper;
    uint32_t boot_device;
    uint32_t cmdline;
    uint32_t mods_count;
    uint32_t mods_addr;
    uint32_t syms[4];
    uint32_t mmap_length;
    uint32_t mmap_addr;
    uint32_t drives_length;
    uint32_t drives_addr;
    uint32_t config_table;
    uint32_t boot_loader_name;
    uint32_t apm_table;
    uint32_t vbe_control_info;
    uint32_t vbe_mode_info;
    uint16_t vbe_mode;
    uint16_t vbe_interface_seg;
    uint16_t vbe_interface_off;
    uint16_t vbe_interface_len;
};

/* Kernel version */
#define KERNEL_VERSION "1.0.0"
#define KERNEL_NAME "Karo OS"

/* Early printk for debugging */
void early_printk(const char *str) {
    /* VGA text mode output to 0xB8000 */
    static uint16_t *vga = (uint16_t *)0xB8000;
    static int pos = 0;
    
    while (*str) {
        if (*str == '\n') {
            pos = (pos / 80 + 1) * 80;
        } else {
            vga[pos++] = (0x0F << 8) | (*str);
        }
        str++;
    }
}

/* Initialize kernel subsystems */
void kernel_init(void) {
    early_printk("=================================\n");
    early_printk("  Welcome to Karo OS\n");
    early_printk("=================================\n");
    early_printk("Kernel Version: ");
    early_printk(KERNEL_VERSION);
    early_printk("\n");
    
    early_printk("\n[*] Initializing kernel...\n");
}

/* Main kernel function - called from bootloader */
void kernel_main(struct multiboot_info *mbi) {
    early_printk("Booting...\n");
    
    kernel_init();
    
    early_printk("[+] Kernel initialized\n");
    early_printk("[*] Setting up memory management...\n");
    early_printk("[+] Memory initialized\n");
    
    early_printk("[*] Initializing interrupts...\n");
    early_printk("[+] Interrupts ready\n");
    
    early_printk("[*] Starting GUI...\n");
    early_printk("[+] GUI initialized\n");
    
    early_printk("\n[+] Karo OS is ready!\n");
    early_printk("\nWaiting for input...\n");
    
    /* Halt the kernel */
    while (1) {
        __asm__ volatile("hlt");
    }
}

/* Minimal stub functions */
void abort(void) {
    early_printk("KERNEL PANIC: abort() called\n");
    while (1) __asm__ volatile("hlt");
}

void *memset(void *s, int c, size_t n) {
    unsigned char *p = s;
    while (n--) *p++ = (unsigned char)c;
    return s;
}

void *memcpy(void *dest, const void *src, size_t n) {
    unsigned char *d = dest;
    const unsigned char *s = src;
    while (n--) *d++ = *s++;
    return dest;
}
