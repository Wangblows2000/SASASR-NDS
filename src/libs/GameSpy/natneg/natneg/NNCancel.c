/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 FindNegotiatorForCookie();
s32 closesocket();

void NNCancel(void) {
    s32 t0 = FindNegotiatorForCookie();
    if (t0 != 0) {
        s32 t1 = *(u32 *)t0;
        if (t1 != -1) {
            closesocket(t1, -1);
        }
        *(u32 *)t0 = -1;
        *(u32 *)((u8 *)t0 + 0x10) = 4;
    }
}

#pragma thumb reset
