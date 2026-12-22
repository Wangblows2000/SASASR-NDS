#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

typedef struct {
    s32 vol;
    u32 next;
} ChVolHi;
extern ChVolHi data_02126cdc[];

void func_020c6ef8(W44Strm *s, int ch, s32 vol) {
    if (ch <= s->numCh - 1) {
        s32 v;
        ch = s->ch[ch];
        data_02126cdc[ch].vol = vol;
        v = func_020d9890(s->vol + data_02126cdc[ch].vol);
        func_020d9184(1 << ch, (u8)v, v >> 8);
    }
}

#pragma thumb reset
