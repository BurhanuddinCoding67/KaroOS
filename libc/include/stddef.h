/* Standard Definitions */

#ifndef _STDDEF_H
#define _STDDEF_H

/* NULL pointer constant */
#define NULL ((void *)0)

/* Size type */
typedef unsigned long size_t;

/* Signed size type */
typedef long ssize_t;

/* Pointer difference type */
typedef long ptrdiff_t;

/* NULL wide character */
#define WCHAR_MAX 0x7FFFFFFF
#define WCHAR_MIN 0

/* offsetof macro */
#define offsetof(type, member) ((size_t)&(((type *)0)->member))

#endif /* _STDDEF_H */
