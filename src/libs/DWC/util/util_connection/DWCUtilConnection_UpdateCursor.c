/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sState_util_connection[];
extern u8 kCursorRects_util_connection[];
extern u8 data_020fdbec[];
extern u8 data_020fdbea[];
extern u8 data_020fdbee[];
s32 DWCUtilCursor_ShowBox();
s32 DWCUtilCursor_ShowPair();

void DWCUtilConnection_UpdateCursor(void) {
    s32 t0 = *(u8 *)sState_util_connection;
    if ((u32)t0 < (u32)4) {
        DWCUtilCursor_ShowBox(*(u16 *)((u8 *)kCursorRects_util_connection + (t0 << 3)), *(u16 *)((u8 *)data_020fdbec + (t0 << 3)), *(u16 *)((u8 *)data_020fdbea + (t0 << 3)), *(u16 *)((u8 *)data_020fdbee + (t0 << 3)));
        return;
    }
    DWCUtilCursor_ShowPair(0, *(u16 *)((u8 *)kCursorRects_util_connection + (t0 << 3)), *(u16 *)((u8 *)data_020fdbec + (t0 << 3)), *(u16 *)((u8 *)data_020fdbea + (t0 << 3)));
}

#pragma thumb reset
