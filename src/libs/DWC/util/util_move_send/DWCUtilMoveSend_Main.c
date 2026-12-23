/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilMoveSend_unk_02080944();
s32 DWCUtilMoveSend_unk_02080948();

void DWCUtilMoveSend_Main(void) {
    DWCUtilMoveSend_unk_02080944();
    DWCUtilMoveSend_unk_02080948();
}

#pragma thumb reset
