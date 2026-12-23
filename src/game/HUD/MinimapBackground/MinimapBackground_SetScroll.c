// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02006ce0_Win {
    u8 flag;
    u8 unk1;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
} UnkStruct_02006ce0_Win;

typedef struct UnkStruct_02006ce0 {
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    u8 unk8[0x18];
    s16 offX;
    s16 offY;
} UnkStruct_02006ce0;

extern UnkStruct_02006ce0_Win sMinimapBgScroll;

void MinimapBackground_SetScroll(UnkStruct_02006ce0 *self, s16 x, s16 y) {
    self->offX = x;
    self->offY = y;
    sMinimapBgScroll.x1 = self->x1 + self->offX;
    sMinimapBgScroll.y1 = self->y1 + self->offY;
    sMinimapBgScroll.x2 = self->x2 + self->offX;
    sMinimapBgScroll.y2 = self->y2 + self->offY;
    sMinimapBgScroll.flag = 1;
}

#pragma thumb reset
