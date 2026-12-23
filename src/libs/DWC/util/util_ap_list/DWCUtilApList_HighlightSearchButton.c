#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[1];
} UnkTab_020fd984;

typedef struct {
    u8 pad0[8];
    void *f8;
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkTab_020fd984 kSearchButtonPalette_util_ap_list;
extern UnkStruct_021202f8 sState_util_ap_list;
void DWCUtilBg_TransferPaletteRow(void *p, s32 a, s32 b);

void DWCUtilApList_HighlightSearchButton(void) {
    UnkTab_020fd984 tab = kSearchButtonPalette_util_ap_list;
    DWCUtilBg_TransferPaletteRow(sState_util_ap_list.obj->f8, tab.v[0], tab.v[0]);
}

#pragma thumb reset
