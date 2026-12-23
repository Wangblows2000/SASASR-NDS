/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sErrorCode_util_error[];

void DWCUtilError_SetCode(s32 p0) {
    *(u32 *)sErrorCode_util_error = p0;
}

#pragma thumb reset
