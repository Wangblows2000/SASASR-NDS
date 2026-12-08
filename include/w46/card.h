#ifndef W46_CARD_H
#define W46_CARD_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* card/backup command context at data_02128940 */
typedef struct UnkCard_02128940 {
    u32 *cmd;      /* 0x00 */
    u32 flags;     /* 0x04 */
    u32 prio;      /* 0x08 */
    u32 pad0c[2];
    s32 lockId;    /* 0x14 */
    s32 lockCount; /* 0x18 */
    u8 queue[8];   /* 0x1c */
    s32 lockMode;  /* 0x24 */
    u8 thread[0x4e8 - 0x28]; /* 0x28 */
    void (*task)(struct UnkCard_02128940 *); /* 0x4e8 */
    void (*cb)(void *);  /* 0x4ec */
    void *cbArg;         /* 0x4f0 */
    u8 busyQueue[8];     /* 0x4f4 */
} UnkCard_02128940;

extern UnkCard_02128940 data_02128940;

#ifdef __cplusplus
}
#endif

#endif
