/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptManager_UnloadAsset();
s32 Heap_unk_02038008();

void Script_UnloadAsset(s32 p0, u8 *p1) {
    ScriptManager_UnloadAsset(*(u32 *)*(u32 *)((u8 *)p1 + 0xc));
    Heap_unk_02038008(0, 3, 0, 0);
}

#pragma thumb reset
