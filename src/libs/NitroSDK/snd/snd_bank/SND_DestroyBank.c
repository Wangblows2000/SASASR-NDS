#include <nitro/types.h>
#include "w187/sndbank.h"

#pragma thumb on
void SND_DestroyBank(W187Bank *bank) {
    int i;
    SNDi_LockMutex();
    for (i = 0; i < 4; i++) {
        W187WaveArc *a = bank->link[i].arc;
        if (a != NULL) {
            if (&bank->link[i] == a->topLink) {
                a->topLink = bank->link[i].next;
                DC_StoreRange(a, 0x3c);
            } else {
                W187WaveArcLink *p = a->topLink;
                while (p != NULL) {
                    W187WaveArcLink *n = p->next;
                    if (&bank->link[i] == n) {
                        break;
                    }
                    p = n;
                }
                p->next = bank->link[i].next;
                DC_StoreRange(p, sizeof(W187WaveArcLink));
            }
        }
    }
    SNDi_UnlockMutex();
}
#pragma thumb reset
