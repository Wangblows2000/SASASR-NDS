/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

s32 WfcLink_ConsumeFriendsChanged(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u8 *)((u8 *)p0 + 0x31b2);
    *(u8 *)((u8 *)p0 + 0x31b2) = 0;
    OS_RestoreInterrupts(t0, 0x31b2, 0);
    return t1;
}

#pragma thumb reset
