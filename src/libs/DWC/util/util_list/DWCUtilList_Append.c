/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilList_InsertBefore();

void DWCUtilList_Append(s32 p0) {
    DWCUtilList_InsertBefore(((u8 *)p0 + 0x8));
}

#pragma thumb reset
