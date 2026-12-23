/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

void NetEventQueue_Push(u8 *p0, u8 *p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 v1 = *(u32 *)((u8 *)p0 + 0x4);
    if (*(u32 *)((u8 *)p0 + 0x4) == 0) {
        *(u32 *)p0 = p1;
        *(u32 *)((u8 *)p0 + 0x4) = p1;
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        v1 = 0;
    } else {
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = *(u32 *)((u8 *)p0 + 0x4);
        s32 t2 = *(u32 *)((u8 *)p0 + 0x4);
        *(u32 *)t2 = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
        v1 = t2;
    }
    OS_RestoreInterrupts(t0, v1);
}

#pragma thumb reset
