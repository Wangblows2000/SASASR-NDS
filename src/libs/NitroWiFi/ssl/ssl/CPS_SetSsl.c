/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OSi_ReferSymbol();
extern u8 OSi_ThreadInfo[];

void CPS_SetSsl(s32 p0) {
    OSi_ReferSymbol(0x2000c54);
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)OSi_ThreadInfo + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u8 *)((u8 *)t0 + 0x9) = p0;
    }
}

#pragma thumb reset
