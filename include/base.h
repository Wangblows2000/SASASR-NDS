/* types used by several libraries */
#ifndef BASE_H
#define BASE_H

#include <nitro/types.h>

typedef volatile u64 vu64;
typedef __SIZE_TYPE__ size_t;
typedef __builtin_va_list va_list;
#ifndef __cplusplus
typedef unsigned short wchar_t;
typedef unsigned char bool;
#endif

#endif /* BASE_H */
