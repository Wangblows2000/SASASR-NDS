/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 sRakuRaku[];
extern u8 sRakuRakuMessages[];
s32 OS_RestoreInterrupts();

s32 RakuRaku_PopMessage(void) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)((u8 *)sRakuRaku + 0x6c);
    s32 v2;
    if (*(u32 *)((u8 *)sRakuRaku + 0x68) == t1) {
        v2 = 0;
    } else {
        s32 t3 = *(u32 *)((u8 *)sRakuRakuMessages + (t1 << 2));
        *(u32 *)((u8 *)sRakuRaku + 0x6c) = (t1 + 0x1);
        if ((t1 + 0x1) >= 4) {
            *(u32 *)((u8 *)sRakuRaku + 0x6c) = 0;
        }
        v2 = t3;
    }
    OS_RestoreInterrupts(t0);
    return v2;
}

#pragma thumb reset
