#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[2];
} UnkPair_020fd8e0;

typedef struct {
    u8 f0;
    u8 pad[3];
    void *data;
} UnkStruct_021202bc;

extern UnkPair_020fd8e0 kItemPaletteRow_util_top_menu;
extern UnkStruct_021202bc sWork_util_top_menu;
void DWCUtilBg_TransferPaletteRow(void *p, s32 a, s32 b);

void DWCUtilTopMenu_HighlightSelectedItem(void) {
    UnkPair_020fd8e0 tab = kItemPaletteRow_util_top_menu;
    DWCUtilBg_TransferPaletteRow(sWork_util_top_menu.data, tab.v[sWork_util_top_menu.f0], tab.v[sWork_util_top_menu.f0]);
}

#pragma thumb reset
