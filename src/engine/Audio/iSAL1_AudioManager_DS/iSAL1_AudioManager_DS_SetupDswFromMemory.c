#include <nitro/types.h>

#pragma thumb on

typedef struct UnkSub_02059fd8 {
    u8 type;
    u8 pad1;
    u16 f2;
} UnkSub_02059fd8;

typedef struct UnkSrc_02059fd8 {
    u8 pad0[0x18];
    UnkSub_02059fd8 sub; /* 0x18 */
    u8 pad1c[8];
    u8 f24[1];           /* 0x24 */
} UnkSrc_02059fd8;

typedef struct UnkDst_02059fd8 {
    u8 pad0[0x30];
    s32 f30;
    void *f34;
    s32 f38;
    u8 pad3c[0x1c];
    u8 f58;
    u8 pad59;
    u8 f5a;
} UnkDst_02059fd8;

s32 iSAL1_AudioManager_DS_SetupDswFromMemory(void *o, UnkDst_02059fd8 *d, UnkSrc_02059fd8 *s, s32 n) {
    UnkSub_02059fd8 *sub = &s->sub;
    d->f34 = s->f24;
    d->f58 = 3;
    d->f38 = n - 0xc;
    d->f30 = sub->f2 << 12;
    switch (sub->type) {
    case 2: d->f5a = 9; break;
    case 0: d->f5a = 7; break;
    case 1: d->f5a = 8; break;
    }
    return 0;
}

#pragma thumb reset
