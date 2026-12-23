#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

BOOL NNS_SndLockChannel(u32 mask);

BOOL NNS_SndStrmAllocChannel(W44Strm *s, int n, const u8 *chs) {
    u32 mask = 0;
    int i;
    for (i = 0; i < n; i++) {
        s->ch[i] = chs[i];
        mask |= 1 << chs[i];
    }
    if (!NNS_SndLockChannel(mask)) {
        return FALSE;
    }
    s->numCh = n;
    s->chMask = mask;
    return TRUE;
}

#pragma thumb reset
