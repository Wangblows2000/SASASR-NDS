/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 CPS_SocConsume();
s32 OS_RestoreInterrupts();

s32 SOCLi_ConsumeCPSBuffer(s32 p0) {
    u32 t0 = *(u32 *)((u8 *)p0 + 0xa0);
    s32 t1 = OS_DisableInterrupts();
    u32 t2 = *(u32 *)(t0 + 0xf8);
    if (t2 != 0) {
        *(u32 *)(t0 + 0xf8) = 0;
        CPS_SocConsume(t2);
    }
    OS_RestoreInterrupts(t1);
    return t2;
}

#pragma thumb reset
