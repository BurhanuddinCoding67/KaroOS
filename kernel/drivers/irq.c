/* Interrupt Handler */

#include <stdint.h>

#define MAX_INTERRUPTS 256

/* Interrupt handler function pointer */
typedef void (*irq_handler_t)(uint32_t irq);

static irq_handler_t irq_handlers[MAX_INTERRUPTS] = {0};

/* Register interrupt handler */
void irq_register(uint32_t irq, irq_handler_t handler) {
    if (irq < MAX_INTERRUPTS) {
        irq_handlers[irq] = handler;
    }
}

/* Unregister interrupt handler */
void irq_unregister(uint32_t irq) {
    if (irq < MAX_INTERRUPTS) {
        irq_handlers[irq] = NULL;
    }
}

/* Handle interrupt */
void irq_handle(uint32_t irq) {
    if (irq < MAX_INTERRUPTS && irq_handlers[irq]) {
        irq_handlers[irq](irq);
    }
}

/* Common IRQ handlers */

/* Timer interrupt (IRQ 0) */
void timer_handler(uint32_t irq) {
    /* Increment system tick */
    extern uint32_t system_ticks;
    system_ticks++;
}

/* Keyboard interrupt (IRQ 1) */
void keyboard_handler(uint32_t irq) {
    /* Read keyboard data */
    extern int keyboard_read(void);
    int key = keyboard_read();
    
    /* Process key */
    if (key > 0) {
        /* Queue key event */
    }
}

/* Mouse interrupt (IRQ 12) */
void mouse_handler(uint32_t irq) {
    /* Read mouse data */
}
