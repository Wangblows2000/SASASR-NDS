#include <nitro/types.h>
#include "w187/sndbank.h"

#pragma thumb on
void SND_AssignWaveArc(W187Bank *bank, int index, W187WaveArc *arc) {
    W187WaveArcLink *t;
    SNDi_LockMutex();
    if (bank->link[index].arc != NULL) {
        if (arc == bank->link[index].arc) {
            SNDi_UnlockMutex();
            return;
        }
        if (&bank->link[index] == bank->link[index].arc->topLink) {
            bank->link[index].arc->topLink = bank->link[index].next;
            DC_StoreRange(bank->link[index].arc, 0x3c);
        } else {
            W187WaveArcLink *p = bank->link[index].arc->topLink;
            while (p != NULL) {
                W187WaveArcLink *n = p->next;
                if (&bank->link[index] == n) {
                    break;
                }
                p = n;
            }
            p->next = bank->link[index].next;
            DC_StoreRange(p, sizeof(W187WaveArcLink));
        }
    }
    t = arc->topLink;
    arc->topLink = &bank->link[index];
    bank->link[index].next = t;
    bank->link[index].arc = arc;
    SNDi_UnlockMutex();
    DC_StoreRange(bank, 0x3c);
    DC_StoreRange(arc, 0x3c);
}
#pragma thumb reset
