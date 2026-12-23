/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Heap_Push();
s32 _Znam();
extern u8 sScriptHeap[];
s32 BlockHeap_Init();
s32 Heap_Pop();

void ScriptHeap_Init(u8 *p0) {
    *(u8 *)((u8 *)p0 + 0x4) = 1;
    Heap_Push(2);
    s32 t0 = _Znam(0x3800);
    *(u32 *)((u8 *)sScriptHeap + 0x8) = t0;
    *(u32 *)sScriptHeap = t0;
    BlockHeap_Init(((u8 *)p0 + 0x8), t0, 0x3800);
    Heap_Pop();
}

#pragma thumb reset
