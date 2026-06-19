/* Memory Management - Page Allocator */

#include <stddef.h>
#include <stdint.h>

#define PAGE_SIZE 4096
#define MAX_PAGES 0x100000  /* 1GB address space */

/* Page flags */
#define PAGE_PRESENT    0x1
#define PAGE_WRITE      0x2
#define PAGE_USER       0x4
#define PAGE_WRITETHROUGH 0x8
#define PAGE_CACHE_DISABLE 0x10

/* Page structure */
typedef struct {
    uint32_t flags;
    uint32_t phys_addr;
} page_t;

static page_t page_table[MAX_PAGES];

/* Initialize page allocator */
void mm_init(void) {
    /* Mark all pages as not present */
    for (int i = 0; i < MAX_PAGES; i++) {
        page_table[i].flags = 0;
        page_table[i].phys_addr = 0;
    }
}

/* Allocate a physical page */
void *page_alloc(void) {
    for (int i = 0; i < MAX_PAGES; i++) {
        if (!(page_table[i].flags & PAGE_PRESENT)) {
            page_table[i].flags |= PAGE_PRESENT | PAGE_WRITE;
            page_table[i].phys_addr = i * PAGE_SIZE;
            return (void *)(uintptr_t)page_table[i].phys_addr;
        }
    }
    return NULL;  /* Out of memory */
}

/* Free a physical page */
void page_free(void *page) {
    uintptr_t addr = (uintptr_t)page;
    int idx = addr / PAGE_SIZE;
    
    if (idx < MAX_PAGES) {
        page_table[idx].flags &= ~PAGE_PRESENT;
    }
}

/* Get page info */
page_t *page_get_info(void *page) {
    uintptr_t addr = (uintptr_t)page;
    int idx = addr / PAGE_SIZE;
    
    if (idx < MAX_PAGES) {
        return &page_table[idx];
    }
    return NULL;
}

/* Set page protection */
void page_set_flags(void *page, uint32_t flags) {
    uintptr_t addr = (uintptr_t)page;
    int idx = addr / PAGE_SIZE;
    
    if (idx < MAX_PAGES) {
        page_table[idx].flags = flags;
    }
}
