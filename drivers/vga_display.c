/* VGA Display Driver */

#include <stdint.h>
#include <stddef.h>

#define VGA_MEMORY 0xB8000
#define VGA_WIDTH  80
#define VGA_HEIGHT 25

/* VGA color codes */
#define VGA_COLOR_BLACK 0
#define VGA_COLOR_BLUE 1
#define VGA_COLOR_GREEN 2
#define VGA_COLOR_CYAN 3
#define VGA_COLOR_RED 4
#define VGA_COLOR_MAGENTA 5
#define VGA_COLOR_BROWN 6
#define VGA_COLOR_LIGHT_GREY 7
#define VGA_COLOR_DARK_GREY 8
#define VGA_COLOR_LIGHT_BLUE 9
#define VGA_COLOR_LIGHT_GREEN 10
#define VGA_COLOR_LIGHT_CYAN 11
#define VGA_COLOR_LIGHT_RED 12
#define VGA_COLOR_LIGHT_MAGENTA 13
#define VGA_COLOR_LIGHT_BROWN 14
#define VGA_COLOR_WHITE 15

static uint16_t *vga = (uint16_t *)VGA_MEMORY;
static int cursor_x = 0;
static int cursor_y = 0;
static uint8_t current_color = (VGA_COLOR_WHITE << 4) | VGA_COLOR_BLACK;

/* Initialize VGA display */
void vga_init(void) {
    vga_clear();
    cursor_x = 0;
    cursor_y = 0;
}

/* Clear screen */
void vga_clear(void) {
    uint16_t blank = (current_color << 8) | ' ';
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga[i] = blank;
    }
}

/* Set color */
void vga_set_color(uint8_t fg, uint8_t bg) {
    current_color = (bg << 4) | fg;
}

/* Write character */
void vga_putchar(char c) {
    if (c == '\n') {
        cursor_y++;
        cursor_x = 0;
    } else if (c == '\t') {
        cursor_x += 4;
    } else {
        vga[cursor_y * VGA_WIDTH + cursor_x] = (current_color << 8) | (unsigned char)c;
        cursor_x++;
    }
    
    /* Handle line wrapping */
    if (cursor_x >= VGA_WIDTH) {
        cursor_x = 0;
        cursor_y++;
    }
    
    /* Handle scrolling */
    if (cursor_y >= VGA_HEIGHT) {
        cursor_y = VGA_HEIGHT - 1;
        /* Scroll up */
        for (int i = 0; i < (VGA_HEIGHT - 1) * VGA_WIDTH; i++) {
            vga[i] = vga[i + VGA_WIDTH];
        }
        /* Clear bottom line */
        uint16_t blank = (current_color << 8) | ' ';
        for (int i = (VGA_HEIGHT - 1) * VGA_WIDTH; i < VGA_HEIGHT * VGA_WIDTH; i++) {
            vga[i] = blank;
        }
    }
}

/* Write string */
void vga_write(const char *s) {
    while (*s) {
        vga_putchar(*s++);
    }
}

/* Get cursor position */
void vga_get_cursor(int *x, int *y) {
    *x = cursor_x;
    *y = cursor_y;
}

/* Set cursor position */
void vga_set_cursor(int x, int y) {
    if (x >= 0 && x < VGA_WIDTH && y >= 0 && y < VGA_HEIGHT) {
        cursor_x = x;
        cursor_y = y;
    }
}
