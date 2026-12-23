/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sWork_util_text[];
s32 DWCUtilText_DestroyBgCanvas();

void DWCUtilText_DestroyBgCanvasOfScreen(s32 p0) {
    DWCUtilText_DestroyBgCanvas(((*(u32 *)sWork_util_text + 0x610) + ((s32)p0 * 0x30)), ((s32)p0 * 0x30), (*(u32 *)sWork_util_text + 0x610));
}

#pragma thumb reset
