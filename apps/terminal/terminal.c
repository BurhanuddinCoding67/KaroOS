/* Karo OS Terminal Emulator Application */

#include <stddef.h>
#include <stdint.h>

#define TERMINAL_WIDTH 80
#define TERMINAL_HEIGHT 24
#define INPUT_BUFFER_SIZE 256

/* Terminal state */
typedef struct {
    char buffer[TERMINAL_WIDTH * TERMINAL_HEIGHT];
    int cursor_x;
    int cursor_y;
    char input_buffer[INPUT_BUFFER_SIZE];
    int input_pos;
} terminal_t;

static terminal_t terminal = {0};

/* Initialize terminal */
void terminal_init(void) {
    terminal.cursor_x = 0;
    terminal.cursor_y = 0;
    terminal.input_pos = 0;
    
    /* Clear buffer */
    for (int i = 0; i < TERMINAL_WIDTH * TERMINAL_HEIGHT; i++) {
        terminal.buffer[i] = ' ';
    }
}

/* Print to terminal */
void terminal_print(const char *str) {
    while (*str) {
        if (*str == '\n') {
            terminal.cursor_y++;
            terminal.cursor_x = 0;
        } else if (*str == '\t') {
            terminal.cursor_x += 4;
        } else {
            int pos = terminal.cursor_y * TERMINAL_WIDTH + terminal.cursor_x;
            if (pos < TERMINAL_WIDTH * TERMINAL_HEIGHT) {
                terminal.buffer[pos] = *str;
                terminal.cursor_x++;
            }
        }
        
        if (terminal.cursor_x >= TERMINAL_WIDTH) {
            terminal.cursor_x = 0;
            terminal.cursor_y++;
        }
        
        if (terminal.cursor_y >= TERMINAL_HEIGHT) {
            terminal.cursor_y = TERMINAL_HEIGHT - 1;
            /* Scroll up */
            for (int i = 0; i < (TERMINAL_HEIGHT - 1) * TERMINAL_WIDTH; i++) {
                terminal.buffer[i] = terminal.buffer[i + TERMINAL_WIDTH];
            }
            /* Clear last line */
            for (int i = (TERMINAL_HEIGHT - 1) * TERMINAL_WIDTH; i < TERMINAL_HEIGHT * TERMINAL_WIDTH; i++) {
                terminal.buffer[i] = ' ';
            }
        }
        
        str++;
    }
}

/* Handle input */
void terminal_input(char c) {
    if (c == '\n' || c == '\r') {
        terminal_print("\n");
        terminal.input_buffer[terminal.input_pos] = 0;
        
        /* Process command */
        terminal_execute_command(terminal.input_buffer);
        
        terminal.input_pos = 0;
    } else if (c == '\b') {
        if (terminal.input_pos > 0) {
            terminal.input_pos--;
            terminal_print("\b");
        }
    } else if (terminal.input_pos < INPUT_BUFFER_SIZE - 1) {
        terminal.input_buffer[terminal.input_pos++] = c;
        char s[2] = {c, 0};
        terminal_print(s);
    }
}

/* Execute command */
void terminal_execute_command(const char *cmd) {
    if (cmd[0] == 0) return;
    
    /* Simple command processor */
    if (cmd[0] == 'c' && cmd[1] == 'd') {
        terminal_print("cd: command not fully implemented\n");
    } else if (cmd[0] == 'l' && cmd[1] == 's') {
        terminal_print("ls: command not fully implemented\n");
    } else if (cmd[0] == 'e' && cmd[1] == 'c' && cmd[2] == 'h' && cmd[3] == 'o') {
        terminal_print("echo: command not fully implemented\n");
    } else {
        terminal_print("Unknown command: ");
        terminal_print(cmd);
        terminal_print("\n");
    }
    
    terminal_print("> ");
}

/* Render terminal */
void terminal_render(void) {
    extern void vga_write(const char *s);
    extern void vga_clear(void);
    
    vga_clear();
    vga_write("=== Karo OS Terminal ===\n");
    
    /* Draw buffer content */
    for (int y = 0; y < TERMINAL_HEIGHT; y++) {
        for (int x = 0; x < TERMINAL_WIDTH; x++) {
            char c = terminal.buffer[y * TERMINAL_WIDTH + x];
            if (c) vga_putchar(c);
        }
        if (y < TERMINAL_HEIGHT - 1) vga_putchar('\n');
    }
}
