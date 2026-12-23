#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0xc];   /* 0x08 */
    u8 f14;         /* 0x14 */
} UnkObj_02120304;

extern UnkObj_02120304 *sWork_util_edit_addr;
extern u8 kDigitX_util_edit_addr[];

void DWCUtilEditAddr_SetCursorPosition(void) {
    UnkObj_02120304 *o = sWork_util_edit_addr;
    s32 n = o->f14;
    u32 *oam;
    s32 idx;
    if (n > 3) {
        n = 3;
    }
    idx = n * 3 + 2;
    oam = o->oam;
    *oam = ((u32)kDigitX_util_edit_addr[(u32)idx] << 23 >> 7) | (0x28 | (*oam & 0xfe00ff00));
}

#pragma thumb reset
