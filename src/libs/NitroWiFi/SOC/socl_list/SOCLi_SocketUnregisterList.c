/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 SOCLi_SocketGetNextPtr();
s32 OS_RestoreInterrupts();

void SOCLi_SocketUnregisterList(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = SOCLi_SocketGetNextPtr(p0, p1);
    if (t1 != 0) {
        *(u32 *)t1 = *(u32 *)((u8 *)p1 + 0xb8);
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
