/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilKeypad_IsOpen();
extern u8 sWork_util_edit_addr[];
void DWCUtilEditAddr_Exit();
s32 DWCUtil_SetState();
s32 DWCUtilMessageBox_Open();
void DWCUtilEditAddr_WaitMessageResult();
void DWCUtilEditAddr_WaitConfirmResult();

void DWCUtilEditAddr_WaitKeypadClosed(void) {
    s32 t0 = DWCUtilKeypad_IsOpen();
    if (t0 == 0) {
        s32 t1 = *(u8 *)((u8 *)*(u32 *)sWork_util_edit_addr + 0x15);
        if (t1 == 0) {
            DWCUtil_SetState((u32)DWCUtilEditAddr_Exit);
            return;
        }
        if (t1 == 2) {
            DWCUtilMessageBox_Open(6, 3, 1, -1, 0);
            DWCUtil_SetState((u32)DWCUtilEditAddr_WaitMessageResult);
            return;
        }
        DWCUtilMessageBox_Open(0x47, 2, 1, -1, 0);
        DWCUtil_SetState((u32)DWCUtilEditAddr_WaitConfirmResult);
    }
}

#pragma thumb reset
