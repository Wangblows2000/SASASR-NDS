/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilSaved_unk_02085674();
s32 DWCUtilSaved_unk_02085678();
s32 DWCUtilMessageBox_IsOpen();
void DWCUtilSaved_StartFadeOut();
s32 DWCUtil_SetState();

void DWCUtilSaved_Main(void) {
    DWCUtilSaved_unk_02085674();
    DWCUtilSaved_unk_02085678();
    s32 t0 = DWCUtilMessageBox_IsOpen();
    if (t0 == 0) {
        DWCUtil_SetState((u32)DWCUtilSaved_StartFadeOut);
    }
}

#pragma thumb reset
