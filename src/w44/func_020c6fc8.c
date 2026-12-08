#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

extern void *data_02126c98[];

void func_020c6fc8(W44Strm *s, void *arg) {
    u32 blkSize = s->bufSize / s->numBlocks;
    u32 ofs = blkSize * s->curBlock;
    int i;
    for (i = 0; i < s->numCh; i++) {
        data_02126c98[i] = (void *)((u8 *)data_02126cd8[s->ch[i]].f0 + ofs);
    }
    s->cb(arg, s->numCh, data_02126c98, blkSize, s->format, s->cbArg);
    s->curBlock++;
    if (s->curBlock >= s->numBlocks) {
        s->curBlock = 0;
    }
}

#pragma thumb reset
