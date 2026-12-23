/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayNth();
s32 memcpy();

void SetElement_darray(u8 *p0, s32 p1, s32 p2) {
    s32 t0 = ArrayNth(p0, p2);
    memcpy(t0, p1, *(u32 *)((u8 *)p0 + 0x8));
}

#pragma thumb reset
