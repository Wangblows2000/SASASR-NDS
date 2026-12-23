// cc: 2.0/sp2p3
#include <nitro/types.h>
#include <w25/pkt.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    s8 fe;
    s8 ff;
    u8 f10[8];
} UnkStruct_020776d0;

void AOSS_WriteHeader(UnkStruct_020776d0 *h, s32 a, s32 b, s32 c, s8 d, s8 e, const void *key) {
    h->f0 = AOSS_HToNs(1);
    h->f2 = 0;
    h->f4 = 0;
    h->f6 = AOSS_HToNs(a);
    h->f8 = 0;
    h->fa = AOSS_HToNs(b);
    h->fc = AOSS_HToNs(c);
    h->fe = d;
    h->ff = e;
    AOSS_MemCpy(h->f10, key, 8);
}

#pragma thumb reset
