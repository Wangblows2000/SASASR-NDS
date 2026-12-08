// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

s32 func_02076d50(W25PktHdr *h);
s32 func_02076af8(s32 a, W25Pkt *p, s32 *cnt, void *x);
s32 func_02076bd4(s32 a, W25Pkt *p, s32 *cnt, void *x);
s32 func_02076cac(s32 a, W25Pkt *p, s32 *cnt, void *x);

s32 func_02076a58(s32 a, W25Pkt *p, s32 *cnt, void *x) {
    W25PktHdr *h = &p->h;
    if (func_02077ce0(p->h.f0) < 1) {
        (*cnt)++;
        return a;
    }
    if (h->fF != 0x11) {
        (*cnt)++;
        return a;
    }
    if (func_02076d50(&p->h) > 0) {
        (*cnt)++;
        return a;
    }
    switch (func_02077ce0(h->f6)) {
    case 0x1010:
        a = func_02076af8(a, p, cnt, x);
        break;
    case 0x2010:
        a = func_02076bd4(a, p, cnt, x);
        break;
    case 0x3010:
        a = func_02076cac(a, p, cnt, x);
        break;
    }
    return a;
}

#pragma thumb reset
