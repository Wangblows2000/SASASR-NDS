#include <nitro/types.h>
#include "w187/sndbank.h"

#pragma thumb on
void SND_DestroyWaveArc(W187WaveArc *arc) {
    W187WaveArcLink *p;
    W187WaveArcLink *n;
    SNDi_LockMutex();
    p = arc->topLink;
    while (p != NULL) {
        n = p->next;
        p->arc = NULL;
        p->next = NULL;
        DC_StoreRange(p, sizeof(W187WaveArcLink));
        p = n;
    }
    SNDi_UnlockMutex();
}
#pragma thumb reset
