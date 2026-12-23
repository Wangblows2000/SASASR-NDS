/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 ArrayLength();
s32 ArrayNth();
s32 gti2ConnectionSendData();

s32 gti2EndReliableMessage(u8 *p0) {
    s32 t0 = ArrayLength(*(u32 *)((u8 *)p0 + 0x60));
    s32 t1 = ArrayNth(*(u32 *)((u8 *)p0 + 0x60), (t0 - 0x1));
    s32 t2 = gti2ConnectionSendData(p0, (*(u32 *)((u8 *)p0 + 0x50) + *(u32 *)t1), *(u32 *)((u8 *)t1 + 0x4), t1);
    if (t2 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)p0 + 0x90) = 0;
    return 1;
}

#pragma thumb reset
