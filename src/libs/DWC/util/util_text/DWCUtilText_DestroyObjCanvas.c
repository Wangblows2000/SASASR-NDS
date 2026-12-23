/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilObjVram_Free();
extern u8 sWork_util_text[];
s32 DWCUtilStack_Push();

void DWCUtilText_DestroyObjCanvas(u8 *p0) {
    DWCUtilObjVram_Free(*(u32 *)((u8 *)p0 + 0x28));
    DWCUtilStack_Push(*(u32 *)((u8 *)*(u32 *)sWork_util_text + 0x670), p0);
}

#pragma thumb reset
