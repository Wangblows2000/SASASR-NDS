// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02006d1c_Win {
    u8 flag;
    u8 unk1;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
} UnkStruct_02006d1c_Win;

extern UnkStruct_02006d1c_Win sMinimapBgScroll;
extern u32 sMinimapBgLayer;
extern u8 sMinimapBgMatrix[];
void G2x_SetBGyAffine_(void *reg, void *param, s32 x1, s32 y1, s32 x2, s32 y2);

void MinimapBackground_VBlank(void) {
    if (sMinimapBgScroll.flag) {
        switch (sMinimapBgLayer) {
        case 0:
        case 1:
            break;
        case 2:
            G2x_SetBGyAffine_((void *)0x04001020, sMinimapBgMatrix, sMinimapBgScroll.x1, sMinimapBgScroll.y1, sMinimapBgScroll.x2, sMinimapBgScroll.y2);
            break;
        case 3:
            G2x_SetBGyAffine_((void *)0x04001030, sMinimapBgMatrix, sMinimapBgScroll.x1, sMinimapBgScroll.y1, sMinimapBgScroll.x2, sMinimapBgScroll.y2);
            break;
        }
        sMinimapBgScroll.flag = 0;
    }
}

#pragma thumb reset
