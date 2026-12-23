#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 attr01;
    u16 attr2;
} UnkOam_020827b8;

typedef struct {
    void *entries;              /* 0x00 */
    u8 pad4[0xc];
    UnkOam_020827b8 *oamA[5];   /* 0x10 */
    UnkOam_020827b8 *oamB[5];   /* 0x24 */
    u8 pad38[0x19];
    u8 f51;                     /* 0x51 */
    u8 pad52[4];
    u8 f56;                     /* 0x56 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
s32 FX_ModS32(s32 a, s32 b);

void DWCUtilApList_SetIconPositions(void) {
    UnkOam_020827b8 *oam;
    s32 y;
    s32 n;
    s32 i;
    y = 0x36 - FX_ModS32(sState_util_ap_list.f2, 0x1c);
    n = sState_util_ap_list.obj->f51;
    if (n > 5) {
        n = 5;
    }
    for (i = 0; i < n; i++) {
        oam = sState_util_ap_list.obj->oamA[i];
        oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)(y - 2) | 0xb30000;
        oam = sState_util_ap_list.obj->oamB[i];
        oam->attr01 = (oam->attr01 & 0xfe00ff00) | (u8)(y + 1) | 0xd20000;
        y += 0x1c;
    }
    sState_util_ap_list.obj->f56 = 1;
}

#pragma thumb reset
