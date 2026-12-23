/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 CPSiFree[];

void CPSi_SslClose(u8 *p0) {
    s32 t0 = *(u32 *)((u8 *)p0 + 0xc);
    *(u8 *)((u8 *)t0 + 0x455) = 0;
    s32 t1 = *(u32 *)((u8 *)t0 + 0x824);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)CPSiFree)(t1, *(u32 *)CPSiFree);
    }
    *(u32 *)((u8 *)t0 + 0x824) = 0;
}

#pragma thumb reset
