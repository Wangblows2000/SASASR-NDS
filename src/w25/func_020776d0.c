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

void func_020776d0(UnkStruct_020776d0 *h, s32 a, s32 b, s32 c, s8 d, s8 e, const void *key) {
    h->f0 = func_02077ca0(1);
    h->f2 = 0;
    h->f4 = 0;
    h->f6 = func_02077ca0(a);
    h->f8 = 0;
    h->fa = func_02077ca0(b);
    h->fc = func_02077ca0(c);
    h->fe = d;
    h->ff = e;
    func_02077bc4(h->f10, key, 8);
}

#pragma thumb reset
