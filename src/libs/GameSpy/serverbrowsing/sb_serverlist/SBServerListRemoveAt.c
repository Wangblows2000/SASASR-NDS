/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayNth();
s32 ArrayDeleteAt();
s32 SBServerListAddToDeadList();

void SBServerListRemoveAt(u8 *p0, s32 p1) {
    s32 t0 = ArrayNth(*(u32 *)((u8 *)p0 + 0x4));
    s32 t1 = *(u32 *)t0;
    ((s32 (*)())*(u32 *)((u8 *)p0 + 0x488))(p0, 2, *(u32 *)t0, *(u32 *)((u8 *)p0 + 0x494));
    ArrayDeleteAt(*(u32 *)((u8 *)p0 + 0x4), p1);
    SBServerListAddToDeadList(p0, t1);
}

#pragma thumb reset
