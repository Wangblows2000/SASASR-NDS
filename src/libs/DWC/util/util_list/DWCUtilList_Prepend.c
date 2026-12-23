/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilList_InsertBefore();

void DWCUtilList_Prepend(u8 *p0) {
    DWCUtilList_InsertBefore(*(u32 *)((u8 *)p0 + 0x4));
}

#pragma thumb reset
