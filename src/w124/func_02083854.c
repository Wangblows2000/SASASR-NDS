#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0xc];   /* 0x08 */
    u8 f14;         /* 0x14 */
} UnkObj_02120304;

extern UnkObj_02120304 *data_02120304;
extern u8 data_020fda40[];

void func_02083854(void) {
    UnkObj_02120304 *o = data_02120304;
    s32 n = o->f14;
    u32 *oam;
    s32 idx;
    if (n > 3) {
        n = 3;
    }
    idx = n * 3 + 2;
    oam = o->oam;
    *oam = ((u32)data_020fda40[(u32)idx] << 23 >> 7) | (0x28 | (*oam & 0xfe00ff00));
}

#pragma thumb reset
