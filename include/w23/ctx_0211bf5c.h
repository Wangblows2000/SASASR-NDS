#ifndef W23_CTX_0211BF5C_H
#define W23_CTX_0211BF5C_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */
typedef void *(*W23AllocFn)(s32 heap, u32 size);
typedef void (*W23FreeFn)(s32 heap, void *ptr, u32 size);

typedef struct {
    W23AllocFn alloc;  /* 0x00 */
    W23FreeFn free;    /* 0x04 */
    u8 flags;          /* 0x08 */
    u8 state;          /* 0x09 */
    u8 sub;            /* 0x0a */
} W23Ctx;

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */
typedef struct {
    u8 *blk2;  /* 0x00 mask 2 */
    u8 *blk4;  /* 0x04 mask 4 */
    u8 *blk8;  /* 0x08 mask 8 */
    u8 *cur;   /* 0x0c mask 1 */
    u8 *blk10; /* 0x10 mask 0x10 */
} W23Blocks;

extern W23Blocks sMemory_ac_main;

void *DWCi_AC_GetMemory(s32 mask);

#ifdef __cplusplus
}
#endif

#endif
