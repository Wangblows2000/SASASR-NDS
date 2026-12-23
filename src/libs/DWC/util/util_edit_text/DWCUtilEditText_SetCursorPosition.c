#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *win;      /* 0x00 */
    u32 *oam;       /* 0x04 */
    u8 text[0x21];  /* 0x08 */
    u8 f29;         /* 0x29 */
} UnkObj_02120300;

extern UnkObj_02120300 *sWork_util_edit_text;
extern u8 kColumnX_util_edit_text[];
extern u8 kCursorRowY_util_edit_text[];

void DWCUtilEditText_SetCursorPosition(void) {
    UnkObj_02120300 *o = sWork_util_edit_text;
    u8 v = o->f29;
    s32 lo = v & 0xf;
    s32 hi = v >> 4;
    u32 *oam;
    if (v >= 0x20) {
        lo = 0xf;
        hi = 1;
    }
    oam = o->oam;
    *oam = (*oam & 0xfe00ff00) | kCursorRowY_util_edit_text[hi] | ((u32)kColumnX_util_edit_text[lo] << 23 >> 7);
}

#pragma thumb reset
