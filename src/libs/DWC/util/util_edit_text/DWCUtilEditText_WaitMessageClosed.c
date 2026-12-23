/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMessageBox_IsOpen();
extern u8 sWork_util_edit_text[];
void DWCUtilEditText_OpenKeyboard();
s32 DWCUtil_SetState();

void DWCUtilEditText_WaitMessageClosed(void) {
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        s32 t1 = *(u32 *)((u8 *)*(u32 *)sWork_util_edit_text + 0x4);
        s32 t2 = *(u32 *)*(u32 *)((u8 *)*(u32 *)sWork_util_edit_text + 0x4);
        *(u32 *)t1 = (0xc1fffcff & *(u32 *)*(u32 *)((u8 *)*(u32 *)sWork_util_edit_text + 0x4));
        DWCUtil_SetState((u32)DWCUtilEditText_OpenKeyboard, t2, t1);
    }
}

#pragma thumb reset
