/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_top_menu[];
s32 DWCUtilSound_PlaySe();
extern u8 data_020fd8f8[];
extern u8 data_020fd8f6[];
extern u8 kItemCursorRects_util_top_menu[];
extern u8 data_020fd8fa[];
s32 DWCUtilCursor_ShowBox();

void DWCUtilTopMenu_MoveSelection(s32 p0) {
    if ((s32)p0 != 1) {
        if ((s32)p0 != 3) {
            s32 t0 = *(u8 *)sWork_util_top_menu;
            *(u8 *)sWork_util_top_menu = (1 ^ *(u8 *)sWork_util_top_menu);
            DWCUtilSound_PlaySe(8, t0);
            DWCUtilCursor_ShowBox(*(u16 *)((u8 *)kItemCursorRects_util_top_menu + (*(u8 *)sWork_util_top_menu << 3)), *(u16 *)((u8 *)data_020fd8f8 + (*(u8 *)sWork_util_top_menu << 3)), *(u16 *)((u8 *)data_020fd8f6 + (*(u8 *)sWork_util_top_menu << 3)), *(u16 *)((u8 *)data_020fd8fa + (*(u8 *)sWork_util_top_menu << 3)));
        }
    }
}

#pragma thumb reset
