/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVm_GrowStack();
s32 ScriptValue_AddRef();

void ScriptVm_PushRefString(u8 *p0, s32 p1) {
    ScriptVm_GrowStack();
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)) = (u32)((u8 *)p1 + 0x2);
    *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)) = 5;
    ScriptValue_AddRef(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + (*(u16 *)((u8 *)p0 + 0x16) << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + *(u16 *)((u8 *)p0 + 0x16)), *(u16 *)((u8 *)p0 + 0x16));
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) + 0x1);
}

#pragma thumb reset
