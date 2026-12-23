// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x30 - 0x18];
    s32 f30;
} UnkObj_0200ad60;

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x14 - 8];
    s32 f14;
    u32 pad18;
    s32 f1c;
    s32 f20;
    u32 pad24;
    UnkObj_0200ad60 *objs[3];
} UnkStruct_0200ad60;

extern u8 kLapCounterGlyphWidths[];

static inline void SetXY(UnkObj_0200ad60 *o, s32 x, s32 y) {
    o->f10 = x;
    o->f14 = y;
}

#pragma thumb on
void HudLapCounter_LayoutDigits(UnkStruct_0200ad60 *s) {
    s32 y = s->f20;
    s32 x;
    s32 i;
    if (!s->f7) {
        y -= 0xa000;
    }
    SetXY(s->objs[0], s->f14, y);
    x = s->f1c;
    for (i = 1; i < 3; i++) {
        SetXY(s->objs[i], x, s->f20);
        x += kLapCounterGlyphWidths[s->objs[i]->f30] << 12;
    }
}
#pragma thumb reset
