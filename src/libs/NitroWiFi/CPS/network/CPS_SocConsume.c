/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];
s32 CPSi_SslConsume();
s32 CPSi_SocConsumeRaw();

void CPS_SocConsume(s32 p0) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x9);
        if (t1 != 0) {
            CPSi_SslConsume(p0, t0, t1);
            return;
        }
        CPSi_SocConsumeRaw();
    }
}

#pragma thumb reset
