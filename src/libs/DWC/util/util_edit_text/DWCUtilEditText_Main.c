/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilEditText_HandleKey();
s32 DWCUtilEditText_unk_02082e60();

void DWCUtilEditText_Main(void) {
    DWCUtilEditText_HandleKey();
    DWCUtilEditText_unk_02082e60();
}

#pragma thumb reset
