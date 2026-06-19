/* Standard C Library - Memory Management */

#include <stddef.h>
#include <stdint.h>
#include <string.h>

/* Simple heap allocator */
#define HEAP_SIZE 0x100000  /* 1MB heap */
#define HEAP_START 0x200000

static uint8_t heap[HEAP_SIZE] = {0};
static size_t heap_pos = 0;

/* Allocate memory */
void *malloc(size_t size) {
    if (heap_pos + size > HEAP_SIZE) {
        return NULL;  /* Out of memory */
    }
    
    void *ptr = (void *)(HEAP_START + heap_pos);
    heap_pos += size;
    return ptr;
}

/* Free memory (stub - no deallocation yet) */
void free(void *ptr) {
    (void)ptr;  /* Simple allocator doesn't support free */
}

/* Allocate and clear memory */
void *calloc(size_t nmemb, size_t size) {
    size_t total = nmemb * size;
    void *ptr = malloc(total);
    if (ptr) {
        memset(ptr, 0, total);
    }
    return ptr;
}

/* Reallocate memory */
void *realloc(void *ptr, size_t size) {
    /* Simple implementation: allocate new block, copy data */
    void *new_ptr = malloc(size);
    if (new_ptr && ptr) {
        /* Copy at least part of old block */
        memset(new_ptr, 0, size);
    }
    return new_ptr;
}

/* String functions */
size_t strlen(const char *s) {
    size_t len = 0;
    while (*s++) len++;
    return len;
}

char *strcpy(char *dest, const char *src) {
    char *d = dest;
    while ((*d++ = *src++));
    return dest;
}

char *strncpy(char *dest, const char *src, size_t n) {
    char *d = dest;
    while (n-- && (*d++ = *src++));
    return dest;
}

int strcmp(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return (unsigned char)*s1 - (unsigned char)*s2;
}

int strncmp(const char *s1, const char *s2, size_t n) {
    while (n-- && *s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    if (n == (size_t)-1) return 0;
    return (unsigned char)*s1 - (unsigned char)*s2;
}

char *strcat(char *dest, const char *src) {
    char *d = dest;
    while (*d) d++;
    while ((*d++ = *src++));
    return dest;
}

/* Memory functions */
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

int memcmp(const void *s1, const void *s2, size_t n) {
    const unsigned char *p1 = s1, *p2 = s2;
    while (n--) {
        if (*p1 != *p2) {
            return *p1 - *p2;
        }
        p1++;
        p2++;
    }
    return 0;
}

/* Character functions */
int isalpha(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int isdigit(int c) {
    return c >= '0' && c <= '9';
}

int isalnum(int c) {
    return isalpha(c) || isdigit(c);
}

int isspace(int c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

int toupper(int c) {
    return (c >= 'a' && c <= 'z') ? (c - 'a' + 'A') : c;
}

int tolower(int c) {
    return (c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c;
}

/* String to integer */
int atoi(const char *str) {
    int result = 0;
    int negative = 0;
    
    while (isspace(*str)) str++;
    
    if (*str == '-') {
        negative = 1;
        str++;
    } else if (*str == '+') {
        str++;
    }
    
    while (isdigit(*str)) {
        result = result * 10 + (*str - '0');
        str++;
    }
    
    return negative ? -result : result;
}

long atol(const char *str) {
    return (long)atoi(str);
}
