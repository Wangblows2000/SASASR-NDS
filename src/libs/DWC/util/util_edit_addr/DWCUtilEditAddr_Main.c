/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilEditAddr_HandleKey();
s32 DWCUtilEditAddr_unk_020836c8();

void DWCUtilEditAddr_Main(void) {
    DWCUtilEditAddr_HandleKey();
    DWCUtilEditAddr_unk_020836c8();
}

#pragma thumb reset
