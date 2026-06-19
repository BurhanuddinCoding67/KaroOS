#ifndef PROCESS_H
#define PROCESS_H
#include <stdint.h>
typedef uint32_t pid_t;
typedef struct { pid_t pid; char name[64]; uint8_t state; } Process;
void process_init(void);
pid_t process_create(const char* name);
void  process_kill(pid_t pid);
#endif
