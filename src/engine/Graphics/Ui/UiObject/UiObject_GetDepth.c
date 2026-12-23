/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _fflt();
s32 _fadd();

void UiObject_GetDepth(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xd8);
    if (t0 != 0) {
        s32 t1 = ((s32 (*)())*(u32 *)(*(u32 *)t0 + 0x90))(t0, *(u32 *)(*(u32 *)t0 + 0x90));
        s32 t2 = _fflt(*(u32 *)((u8 *)p0 + 0x54));
        _fadd(t2, t1);
        return;
    }
    _fflt(*(u32 *)((u8 *)p0 + 0x54));
}

#pragma thumb reset
