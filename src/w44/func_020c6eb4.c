#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

void func_020c6eb4(W44Strm *s, s32 vol) {
    int i;
    s->vol = vol;
    for (i = 0; i < s->numCh; i++) {
        u32 ch = s->ch[i];
        s32 v = func_020d9890(s->vol + data_02126cd8[ch].vol);
        func_020d9184(1 << ch, (u8)v, v >> 8);
    }
}

#pragma thumb reset
