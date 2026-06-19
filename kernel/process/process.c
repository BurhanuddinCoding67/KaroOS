/* Process Management */

#include <stddef.h>
#include <stdint.h>

#define MAX_PROCESSES 256
#define PROCESS_STACK_SIZE 8192

/* Process states */
#define PROCESS_RUNNABLE 0
#define PROCESS_RUNNING 1
#define PROCESS_BLOCKED 2
#define PROCESS_ZOMBIE 3

/* Process control block */
typedef struct {
    uint32_t pid;
    uint32_t parent_pid;
    uint32_t state;
    uint32_t priority;
    void *stack;
    void *heap;
    uint32_t cpu_time;
} process_t;

static process_t process_table[MAX_PROCESSES];
static uint32_t next_pid = 1;
static process_t *current_process = NULL;

/* Initialize process manager */
void process_init(void) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        process_table[i].pid = 0;
        process_table[i].state = PROCESS_ZOMBIE;
    }
}

/* Create a new process */
uint32_t process_create(void (*entry)(void), uint32_t priority) {
    /* Find empty slot */
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].state == PROCESS_ZOMBIE) {
            process_table[i].pid = next_pid++;
            process_table[i].state = PROCESS_RUNNABLE;
            process_table[i].priority = priority;
            process_table[i].cpu_time = 0;
            
            return process_table[i].pid;
        }
    }
    
    return 0;  /* No free process slots */
}

/* Get current process */
process_t *process_get_current(void) {
    return current_process;
}

/* Set current process */
void process_set_current(uint32_t pid) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].pid == pid) {
            current_process = &process_table[i];
            return;
        }
    }
}

/* Kill a process */
void process_kill(uint32_t pid) {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (process_table[i].pid == pid) {
            process_table[i].state = PROCESS_ZOMBIE;
            return;
        }
    }
}

/* Schedule next process (round-robin) */
void process_schedule(void) {
    static int last_idx = 0;
    
    for (int i = 0; i < MAX_PROCESSES; i++) {
        int idx = (last_idx + i + 1) % MAX_PROCESSES;
        if (process_table[idx].state == PROCESS_RUNNABLE) {
            current_process = &process_table[idx];
            process_table[idx].state = PROCESS_RUNNING;
            last_idx = idx;
            return;
        }
    }
}
