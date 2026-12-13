#include <nitro/types.h>
#include "w187/sndbank.h"

#pragma thumb on
void func_020d98e4(W187Bank *bank, int index, W187WaveArc *arc) {
    W187WaveArcLink *t;
    func_020d92d8();
    if (bank->link[index].arc != NULL) {
        if (arc == bank->link[index].arc) {
            func_020d92e8();
            return;
        }
        if (&bank->link[index] == bank->link[index].arc->topLink) {
            bank->link[index].arc->topLink = bank->link[index].next;
            func_020d7510(bank->link[index].arc, 0x3c);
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
            func_020d7510(p, sizeof(W187WaveArcLink));
        }
    }
    t = arc->topLink;
    arc->topLink = &bank->link[index];
    bank->link[index].next = t;
    bank->link[index].arc = arc;
    func_020d92e8();
    func_020d7510(bank, 0x3c);
    func_020d7510(arc, 0x3c);
}
#pragma thumb reset
