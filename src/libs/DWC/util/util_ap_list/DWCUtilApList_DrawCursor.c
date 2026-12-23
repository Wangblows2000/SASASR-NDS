/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_ap_list[];
extern u8 kCursorRects_util_ap_list[];
extern u8 data_020fd9bc[];
extern u8 data_020fd9ba[];
s32 DWCUtilCursor_ShowPair();

void DWCUtilApList_DrawCursor(void) {
    s32 t0 = *(u8 *)sState_util_ap_list;
    s32 v1 = 2;
    if ((u32)t0 >= (u32)4) {
        v1 = 3;
    }
    DWCUtilCursor_ShowPair(v1, *(u16 *)((u8 *)kCursorRects_util_ap_list + (t0 << 3)), *(u16 *)((u8 *)data_020fd9bc + (t0 << 3)), *(u16 *)((u8 *)data_020fd9ba + (t0 << 3)));
}

#pragma thumb reset
