/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 NNS_SndArcSetCurrent();
s32 NNS_SndArcGetFileAddress();
s32 NNS_SndArcSetFileAddress();
s32 OS_RestoreInterrupts();

void func_020c7d98(s32 p0, s32 p1, s32 p2) {
    if ((s32)p1 != 0) {
        s32 t0 = OS_DisableInterrupts();
        s32 t1 = NNS_SndArcSetCurrent(p1);
        s32 t2 = NNS_SndArcGetFileAddress(p2);
        if ((s32)p0 == t2) {
            NNS_SndArcSetFileAddress(p2, 0);
        }
        NNS_SndArcSetCurrent(t1);
        OS_RestoreInterrupts(t0);
    }
}

#pragma thumb reset
