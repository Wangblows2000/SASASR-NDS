/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilFile_Unload();
extern u8 sPool_util_message[];
s32 DWCUtilStack_Push();

void DWCUtilMessage_Unload(u8 *p0) {
    DWCUtilFile_Unload(*(u32 *)((u8 *)p0 + 0x8));
    DWCUtilStack_Push(*(u32 *)((u8 *)*(u32 *)sPool_util_message + 0x60), p0);
}

#pragma thumb reset
