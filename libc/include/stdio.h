/* Standard I/O */

#ifndef _STDIO_H
#define _STDIO_H

#include <stddef.h>
#include <stdint.h>

/* File descriptor constants */
#define STDIN  0
#define STDOUT 1
#define STDERR 2

/* printf/sprintf family */
int printf(const char *fmt, ...);
int sprintf(char *str, const char *fmt, ...);
int snprintf(char *str, size_t size, const char *fmt, ...);
int vprintf(const char *fmt, void *args);
int vsprintf(char *str, const char *fmt, void *args);

/* putchar/puts */
int putchar(int c);
int puts(const char *s);

/* getchar */
int getchar(void);

#endif /* _STDIO_H */
