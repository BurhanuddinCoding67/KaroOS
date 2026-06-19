#ifndef KERNEL_H
#define KERNEL_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#define KARO_VERSION "0.1.0"
#define KARO_NAME    "Karo OS"
void kpanic(const char* msg);
void klog(const char* msg);
#endif
