/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210bff4[];
s32 ScriptHeap_Alloc();

void VMRefString_Alloc(s32 p0) {
    s32 t0 = ScriptHeap_Alloc(((u8 *)p0 + 0x2), data_0210bff4);
    *(u16 *)t0 = 0;
    *(u8 *)((u8 *)t0 + 0x2) = 0;
}

#pragma thumb reset
