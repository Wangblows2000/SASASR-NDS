/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 sScriptHeap[];
s32 _ZdaPv();

void ScriptHeap_FreeBuffer(void) {
    _ZdaPv(*(u32 *)((u8 *)sScriptHeap + 0x8));
}

#pragma thumb reset
