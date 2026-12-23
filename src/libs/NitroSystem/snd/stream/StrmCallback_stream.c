#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

extern void *sBuffer_stream[];

void StrmCallback_stream(W44Strm *s, void *arg) {
    u32 blkSize = s->bufSize / s->numBlocks;
    u32 ofs = blkSize * s->curBlock;
    int i;
    for (i = 0; i < s->numCh; i++) {
        sBuffer_stream[i] = (void *)((u8 *)sStrmChannel[s->ch[i]].f0 + ofs);
    }
    s->cb(arg, s->numCh, sBuffer_stream, blkSize, s->format, s->cbArg);
    s->curBlock++;
    if (s->curBlock >= s->numBlocks) {
        s->curBlock = 0;
    }
}

#pragma thumb reset
