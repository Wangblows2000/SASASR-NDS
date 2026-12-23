/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ScriptValue_Release();

void ScriptVm_PopToStackSlot(u8 *p0, s32 p1) {
    if ((s32)p1 != (*(u16 *)((u8 *)p0 + 0x16) - 0x1)) {
        ScriptValue_Release(*(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + ((s32)p1 << 2)), *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + (s32)p1));
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + ((s32)p1 << 2)) = *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0xc) + ((*(u16 *)((u8 *)p0 + 0x16) - 0x1) << 2));
        *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + (s32)p1) = *(u8 *)((u8 *)*(u32 *)((u8 *)p0 + 0x10) + (*(u16 *)((u8 *)p0 + 0x16) - 0x1));
    }
    *(u16 *)((u8 *)p0 + 0x16) = (*(u16 *)((u8 *)p0 + 0x16) - 0x1);
}

#pragma thumb reset
