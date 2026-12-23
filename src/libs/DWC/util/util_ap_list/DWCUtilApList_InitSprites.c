#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x0;
    u16 x2;
    u16 x4;
} UnkObj_02081f44;

typedef struct {
    u8 pad0[0x10];
    UnkObj_02081f44 *x10[5];
    UnkObj_02081f44 *x24[5];
    u8 pad38[0xa];
    u16 x42[3];
    u16 x48[4];
    u8 pad50;
    u8 x51;
} UnkStruct_02081f44;

typedef struct {
    u32 x0;
    UnkStruct_02081f44 *x4;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 sState_util_ap_list;
extern u8 kSecurityImages_util_ap_list[];
extern u8 kSignalImages_util_ap_list[];

UnkObj_02081f44 *DWCUtilCell_CreateOam(s32 a, s32 b);
void DWCUtilCell_CopyToOam(s32 a, s32 b, void *c);

void DWCUtilApList_InitSprites(void) {
    s32 n = sState_util_ap_list.x4->x51;
    s32 i;
    u32 j;
    u32 k;

    if (n > 5) {
        n = 5;
    }
    for (i = 0; i < n; i++) {
        sState_util_ap_list.x4->x10[i] = DWCUtilCell_CreateOam(0, 0x2e);
        sState_util_ap_list.x4->x24[i] = DWCUtilCell_CreateOam(0, 0x18);
    }
    for (j = 0; j < 3; j++) {
        DWCUtilCell_CopyToOam(0, kSecurityImages_util_ap_list[j], sState_util_ap_list.x4->x10[0]);
        sState_util_ap_list.x4->x42[j] = sState_util_ap_list.x4->x10[0]->x4 & 0x3ff;
    }
    for (k = 0; k < 4; k++) {
        DWCUtilCell_CopyToOam(0, kSignalImages_util_ap_list[k], sState_util_ap_list.x4->x24[0]);
        sState_util_ap_list.x4->x48[k] = sState_util_ap_list.x4->x24[0]->x4 & 0x3ff;
    }
    for (i = 0; i < n; i++) {
        sState_util_ap_list.x4->x10[i]->x4 = (sState_util_ap_list.x4->x10[i]->x4 & ~0xc00) | 0xc00;
        sState_util_ap_list.x4->x24[i]->x4 = (sState_util_ap_list.x4->x24[i]->x4 & ~0xc00) | 0xc00;
    }
}

#pragma thumb reset
