#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
    void *f4;
} UnkStruct_02120334;

typedef struct {
    u8 v[4];
} UnkTab4_020fdc40;

extern UnkStruct_02120334 sWork_util_select_method;
extern UnkTab4_020fdc40 kPaletteRow_util_select_method;
void DWCUtilBg_TransferPaletteRow(void *p, s32 a, s32 b);

void DWCUtilSelectMethod_HighlightSelection(void) {
    UnkTab4_020fdc40 tab = kPaletteRow_util_select_method;
    DWCUtilBg_TransferPaletteRow(sWork_util_select_method.f4, tab.v[sWork_util_select_method.f1], tab.v[sWork_util_select_method.f1]);
}

#pragma thumb reset
