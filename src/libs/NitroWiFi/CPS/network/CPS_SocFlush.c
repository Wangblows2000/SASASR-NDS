/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 OSi_ThreadInfo[];
s32 CPSi_SocWrite2();

void CPS_SocFlush(void) {
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
    if (t0 != 0) {
        s32 t1 = *(u32 *)((u8 *)t0 + 0x6c);
        if (t1 != 0) {
            CPSi_SocWrite2(*(u32 *)((u8 *)t0 + 0x68), t1, 0, 0);
            *(u32 *)((u8 *)t0 + 0x6c) = 0;
        }
    }
}

#pragma thumb reset
