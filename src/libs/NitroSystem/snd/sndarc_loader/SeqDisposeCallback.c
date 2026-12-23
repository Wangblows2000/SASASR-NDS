/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020c7d98();
s32 SND_InvalidateSeqData();

void SeqDisposeCallback(s32 p0, s32 p1, s32 p2, s32 p3) {
    func_020c7d98(p0, p2, p3);
    SND_InvalidateSeqData(p0, ((s32)p0 + (s32)p1));
}

#pragma thumb reset
