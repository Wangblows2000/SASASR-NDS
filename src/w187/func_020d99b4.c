#include <nitro/types.h>
#include "w187/sndbank.h"

#pragma thumb on
void func_020d99b4(W187WaveArc *arc) {
    W187WaveArcLink *p;
    W187WaveArcLink *n;
    func_020d92d8();
    p = arc->topLink;
    while (p != NULL) {
        n = p->next;
        p->arc = NULL;
        p->next = NULL;
        func_020d7510(p, sizeof(W187WaveArcLink));
        p = n;
    }
    func_020d92e8();
}
#pragma thumb reset
