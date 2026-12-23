/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptGlobalTree_UpdateHeight();

s32 ScriptGlobalTree_RotateRight(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)p1;
    s32 t1 = *(u32 *)((u8 *)*(u32 *)p1 + 0x4);
    s32 t2 = *(u32 *)((u8 *)*(u32 *)((u8 *)*(u32 *)p1 + 0x4) + 0x8);
    *(u32 *)p1 = t1;
    *(u32 *)((u8 *)t1 + 0xc) = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)((u8 *)t1 + 0x8) = t0;
    *(u32 *)((u8 *)t0 + 0xc) = t1;
    *(u32 *)((u8 *)t0 + 0x4) = t2;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0xc) = t0;
    }
    ScriptGlobalTree_UpdateHeight(p0, t0, t2, t0);
    ScriptGlobalTree_UpdateHeight(p0, t1);
    return t1;
}

#pragma thumb reset
