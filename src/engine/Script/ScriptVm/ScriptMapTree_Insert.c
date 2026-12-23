/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptMapTree_InsertNode();

void ScriptMapTree_Insert(s32 p0, u8 *p1) {
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)p1 + 0x8) = 0;
    *(u32 *)((u8 *)p1 + 0xc) = 0;
    *(u32 *)p1 = 0;
    ScriptMapTree_InsertNode(p0, p1, 0);
}

#pragma thumb reset
