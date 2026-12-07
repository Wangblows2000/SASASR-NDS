/* w13: object with three 0x40-byte entry tables selected by mode at +0x1300. */
#ifndef W13_ENT40_H
#define W13_ENT40_H

#include <nitro/types.h>

typedef struct {
    u32 f0;
    char f4[0xb];
    char ff[0xb];
    char f1a[0x16];
    u32 f30;
    u32 f34;
    u8 pad38[8];
} UnkEnt40_w13;

typedef struct {
    UnkEnt40_w13 a[6];
    UnkEnt40_w13 b[64];
    UnkEnt40_w13 c[6];
    s32 mode;
    u8 pad1304[0x40];
    s32 page;
} UnkObj40_w13;

#endif
