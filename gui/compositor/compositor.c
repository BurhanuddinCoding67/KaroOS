/* GUI Compositor - Window Manager */

#include <stdint.h>
#include <stddef.h>

#define MAX_WINDOWS 256
#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 768

/* Window flags */
#define WINDOW_VISIBLE 0x1
#define WINDOW_FOCUSED 0x2
#define WINDOW_MINIMIZED 0x4
#define WINDOW_MAXIMIZED 0x8

/* Window structure */
typedef struct {
    uint32_t id;
    int x, y;
    int width, height;
    uint32_t flags;
    uint32_t color;
    char title[256];
} window_t;

static window_t windows[MAX_WINDOWS];
static uint32_t next_window_id = 1;
static window_t *focused_window = NULL;

/* Initialize compositor */
void compositor_init(void) {
    for (int i = 0; i < MAX_WINDOWS; i++) {
        windows[i].id = 0;
        windows[i].flags = 0;
    }
    
    /* Clear framebuffer */
    uint32_t *fb = (uint32_t *)0xFD000000;
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        fb[i] = 0x1a1a1a;  /* Dark background */
    }
}

/* Create window */
uint32_t window_create(int x, int y, int width, int height, const char *title) {
    for (int i = 0; i < MAX_WINDOWS; i++) {
        if (windows[i].id == 0) {
            windows[i].id = next_window_id++;
            windows[i].x = x;
            windows[i].y = y;
            windows[i].width = width;
            windows[i].height = height;
            windows[i].flags = WINDOW_VISIBLE;
            windows[i].color = 0x0A0E27;  /* Karo OS dark blue */
            
            /* Copy title */
            int len = 0;
            while (title[len] && len < 255) {
                windows[i].title[len] = title[len];
                len++;
            }
            windows[i].title[len] = 0;
            
            return windows[i].id;
        }
    }
    return 0;
}

/* Destroy window */
void window_destroy(uint32_t id) {
    for (int i = 0; i < MAX_WINDOWS; i++) {
        if (windows[i].id == id) {
            windows[i].id = 0;
            if (focused_window && focused_window->id == id) {
                focused_window = NULL;
            }
            return;
        }
    }
}

/* Focus window */
void window_focus(uint32_t id) {
    for (int i = 0; i < MAX_WINDOWS; i++) {
        if (windows[i].id == id) {
            focused_window = &windows[i];
            windows[i].flags |= WINDOW_FOCUSED;
            return;
        }
    }
}

/* Move window */
void window_move(uint32_t id, int x, int y) {
    for (int i = 0; i < MAX_WINDOWS; i++) {
        if (windows[i].id == id) {
            windows[i].x = x;
            windows[i].y = y;
            return;
        }
    }
}

/* Resize window */
void window_resize(uint32_t id, int width, int height) {
    for (int i = 0; i < MAX_WINDOWS; i++) {
        if (windows[i].id == id) {
            windows[i].width = width;
            windows[i].height = height;
            return;
        }
    }
}

/* Get focused window */
window_t *window_get_focused(void) {
    return focused_window;
}

/* Render all windows */
void compositor_render(void) {
    /* Clear framebuffer */
    uint32_t *fb = (uint32_t *)0xFD000000;
    for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT; i++) {
        fb[i] = 0x1a1a1a;
    }
    
    /* Draw windows */
    for (int i = 0; i < MAX_WINDOWS; i++) {
        if (windows[i].id && (windows[i].flags & WINDOW_VISIBLE)) {
            /* Draw window background */
            for (int y = windows[i].y; y < windows[i].y + windows[i].height; y++) {
                for (int x = windows[i].x; x < windows[i].x + windows[i].width; x++) {
                    if (x >= 0 && x < SCREEN_WIDTH && y >= 0 && y < SCREEN_HEIGHT) {
                        fb[y * SCREEN_WIDTH + x] = windows[i].color;
                    }
                }
            }
        }
    }
}
