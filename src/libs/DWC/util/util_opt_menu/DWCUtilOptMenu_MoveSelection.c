/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_opt_menu[];
s32 FX_ModS32();
s32 DWCUtilSound_PlaySe();
extern u8 data_020fd940[];
extern u8 data_020fd93e[];
extern u8 data_020fd942[];
extern u8 kItemCursorRects_util_opt_menu[];
s32 DWCUtilCursor_ShowBox();

void DWCUtilOptMenu_MoveSelection(s32 p0) {
    s32 v0 = (s32)p0;
    s32 v1;
    if ((s32)p0 == 1) {
        v0 = (*(u8 *)sWork_util_opt_menu + 0x2);
        v1 = (s32)sWork_util_opt_menu;
    } else {
        v0 = (*(u8 *)sWork_util_opt_menu + 0x1);
        v1 = (s32)sWork_util_opt_menu;
    }
    s32 t2 = FX_ModS32(v0, 3);
    *(u8 *)v1 = t2;
    DWCUtilSound_PlaySe(8);
    DWCUtilCursor_ShowBox(*(u16 *)((u8 *)kItemCursorRects_util_opt_menu + (*(u8 *)sWork_util_opt_menu << 3)), *(u16 *)((u8 *)data_020fd940 + (*(u8 *)sWork_util_opt_menu << 3)), *(u16 *)((u8 *)data_020fd93e + (*(u8 *)sWork_util_opt_menu << 3)), *(u16 *)((u8 *)data_020fd942 + (*(u8 *)sWork_util_opt_menu << 3)));
}

#pragma thumb reset
