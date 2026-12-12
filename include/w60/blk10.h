#ifndef W60_BLK10_H
#define W60_BLK10_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 0x24-byte slot at blk10 + 0x300 */
typedef struct {
    u8 lo : 4;
    u8 hi : 4;
    u8 type;       /* 0x01 */
    u8 unk2;
    u8 len;        /* 0x03 */
    u8 data[0x20]; /* 0x04 */
} W60Slot;

/* 0xc0-byte entry at blk10 + 0x470 */
typedef struct {
    u8 pad0[0xa];
    u16 len;       /* 0x0a */
    u8 data[0x20]; /* 0x0c */
    u8 pad2c[0xc0 - 0x2c];
} W60Ent;

typedef struct {
    u8 pad0[0x300];
    W60Slot slot[9];    /* 0x300 */
    u8 pad444[0x470 - 0x444];
    W60Ent ent[1];      /* 0x470 */
} W60Blk10Head;

/* Alternate view used by the send/retry functions. */
typedef struct {
    u8 pad0[4];
    u8 f4[8];      /* 0x04 */
    u8 fc[0x2a];   /* 0x0c */
    u16 f36;       /* 0x36 */
    u8 pad38[0xc0 - 0x38];
} W60Ent2;

typedef struct {
    u8 lo[3];
    u8 b0 : 7;
    u8 flag : 1;
} W60Flag;

typedef struct {
    u8 pad0[0x300];
    W60Slot slot[9];         /* 0x300 */
    W60Flag flags[11];       /* 0x444 */
    W60Ent2 ent[11];         /* 0x470 */
    u64 tick;                /* 0xcb0 */
    u8 padcb8[0xd0f - 0xcb8];
    u8 idx;                  /* 0xd0f */
    u8 cnt;                  /* 0xd10 */
    s8 sel;                  /* 0xd11 */
    u8 n;                    /* 0xd12 */
    u8 padd13[2];
    u8 round;                /* 0xd15 */
    u8 padd16[0xd24 - 0xd16];
    u16 timeout;             /* 0xd24 */
} W60Blk10;

#ifdef __cplusplus
}
#endif

#endif
