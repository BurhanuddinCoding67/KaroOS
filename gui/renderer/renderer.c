/* GUI Renderer - Graphics Backend */

#include <stdint.h>

#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 768
#define FRAMEBUFFER 0xFD000000

/* Initialize renderer */
void renderer_init(void) {
    /* Clear framebuffer to black */
    uint32_t *fb = (uint32_t *)FRAMEBUFFER;
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        fb[i] = 0x000000;
    }
}

/* Draw pixel */
void render_pixel(int x, int y, uint32_t color) {
    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
        uint32_t *fb = (uint32_t *)FRAMEBUFFER;
        fb[y * SCREEN_WIDTH + x] = color;
    }
}

/* Draw rectangle */
void render_rect(int x, int y, int width, int height, uint32_t color) {
    for (int py = y; py < y + height; py++) {
        for (int px = x; px < x + width; px++) {
            render_pixel(px, py, color);
        }
    }
}

/* Draw line (Bresenham's algorithm) */
void render_line(int x0, int y0, int x1, int y1, uint32_t color) {
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
    int sx = (x1 > x0) ? 1 : -1;
    int sy = (y1 > y0) ? 1 : -1;
    int err = dx - dy;
    
    while (1) {
        render_pixel(x0, y0, color);
        
        if (x0 == x1 && y0 == y1) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x0 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y0 += sy;
        }
    }
}

/* Draw circle (Midpoint circle algorithm) */
void render_circle(int cx, int cy, int radius, uint32_t color) {
    int x = 0;
    int y = radius;
    int d = 3 - 2 * radius;
    
    while (x <= y) {
        render_pixel(cx + x, cy + y, color);
        render_pixel(cx - x, cy + y, color);
        render_pixel(cx + x, cy - y, color);
        render_pixel(cx - x, cy - y, color);
        render_pixel(cx + y, cy + x, color);
        render_pixel(cx - y, cy + x, color);
        render_pixel(cx + y, cy - x, color);
        render_pixel(cx - y, cy - x, color);
        
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

/* Fill rectangle */
void render_fill_rect(int x, int y, int width, int height, uint32_t color) {
    render_rect(x, y, width, height, color);
}

/* Clear screen */
void render_clear(uint32_t color) {
    render_rect(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, color);
}
