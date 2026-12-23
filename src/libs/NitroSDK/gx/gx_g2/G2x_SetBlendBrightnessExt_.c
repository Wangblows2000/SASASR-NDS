#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 a;
    u16 b;
    u16 c;
} UnkStruct_020ce52c;

void G2x_SetBlendBrightnessExt_(UnkStruct_020ce52c *p, s32 x, s32 y, s32 z, s32 w, s32 v) {
    p->b = z | (w << 8);
    if (v < 0) {
        p->a = (x | 0xc0) | (y << 8);
        p->c = -v;
        return;
    }
    p->a = (x | 0x80) | (y << 8);
    p->c = v;
}

#pragma thumb reset
