/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptVariant_SetValue();
s32 ScriptValue_Release();

void ScriptVm_PopVariant(u8 *p0, u8 *p1) {
    *(u16 *)((u8 *)p1 + 0x16) = (*(u16 *)((u8 *)p1 + 0x16) - 0x1);
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    ScriptVariant_SetValue(p0, (*(u32 *)((u8 *)p1 + 0xc) + (*(u16 *)((u8 *)p1 + 0x16) << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p1 + 0x10) + *(u16 *)((u8 *)p1 + 0x16)), *(u16 *)((u8 *)p1 + 0x16));
    ScriptValue_Release(*(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + (*(u16 *)((u8 *)p1 + 0x16) << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p1 + 0x10) + *(u16 *)((u8 *)p1 + 0x16)), *(u16 *)((u8 *)p1 + 0x16));
}

#pragma thumb reset
