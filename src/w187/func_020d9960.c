#include <nitro/types.h>
#include "w187/sndbank.h"

#pragma thumb on
void func_020d9960(W187Bank *bank) {
    int i;
    func_020d92d8();
    for (i = 0; i < 4; i++) {
        W187WaveArc *a = bank->link[i].arc;
        if (a != NULL) {
            if (&bank->link[i] == a->topLink) {
                a->topLink = bank->link[i].next;
                func_020d7510(a, 0x3c);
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
                func_020d7510(p, sizeof(W187WaveArcLink));
            }
        }
    }
    func_020d92e8();
}
#pragma thumb reset
