/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 gFrontEndScene[];
s32 FrontEndScene_LoadModel();

void ScriptScene_AddModel(s32 p0, u8 *p1) {
    FrontEndScene_LoadModel(*(u32 *)gFrontEndScene, *(u32 *)*(u32 *)((u8 *)p1 + 0xc));
}

#pragma thumb reset
