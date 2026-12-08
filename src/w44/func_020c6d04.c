#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

BOOL func_020c65fc(u32 mask);

BOOL func_020c6d04(W44Strm *s, int n, const u8 *chs) {
    u32 mask = 0;
    int i;
    for (i = 0; i < n; i++) {
        s->ch[i] = chs[i];
        mask |= 1 << chs[i];
    }
    if (!func_020c65fc(mask)) {
        return FALSE;
    }
    s->numCh = n;
    s->chMask = mask;
    return TRUE;
}

#pragma thumb reset
