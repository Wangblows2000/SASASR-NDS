#ifndef W71_CARD_H
#define W71_CARD_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* full layout of the card context at cardi_common (see include/w46/card.h) */
typedef struct W71DmaIf {
    void (*f0)(u32);
    void (*stop)(u32);   /* 0x04 */
} W71DmaIf;

typedef struct W71Card {
    u32 *cmd;      /* 0x00 */
    u32 flags;     /* 0x04 */
    u32 prio;      /* 0x08 */
    u32 fc;        /* 0x0c */
    u32 f10;       /* 0x10 */
    s32 lockId;    /* 0x14 */
    s32 lockCount; /* 0x18 */
    u8 queue[8];   /* 0x1c */
    s32 lockMode;  /* 0x24 */
    u8 thread[0x4e8 - 0x28]; /* 0x28 */
    void (*task)(struct W71Card *); /* 0x4e8 */
    void (*cb)(void *);  /* 0x4ec */
    void *cbArg;         /* 0x4f0 */
    u8 busyQueue[8];     /* 0x4f4 */
    u32 src;             /* 0x4fc */
    u32 dst;             /* 0x500 */
    u32 len;             /* 0x504 */
    s32 dma;             /* 0x508 */
    W71DmaIf *dmaIf;     /* 0x50c */
} W71Card;

/* rom read state at sRomStat_card_rom */
typedef struct W71Rom {
    u32 base;     /* 0x00 */
    u32 f4;       /* 0x04 */
    u32 f8;
    void *readFunc; /* 0x0c */
    u32 f10;
    void *f14;    /* 0x14 */
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u32 f28;
} W71Rom;

#ifdef __cplusplus
}
#endif

#endif
