/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilOptMenu_HandleInput();
s32 DWCUtilOptMenu_unk_02080684();
s32 DWCUtilOptMenu_CheckResult();

void DWCUtilOptMenu_Main(void) {
    DWCUtilOptMenu_HandleInput();
    DWCUtilOptMenu_unk_02080684();
    DWCUtilOptMenu_CheckResult();
}

#pragma thumb reset
