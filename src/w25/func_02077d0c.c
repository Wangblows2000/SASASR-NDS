// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u32 f8;
    u8 padc[0xc];
    u32 f18;
    u32 f1c;
    u32 f20;
} UnkStruct_0211dd74;

extern UnkStruct_0211dd74 data_0211dd74;

void func_02077bd4(void *dst, s32 v, u32 n);
s32 func_020d8af0(u32 *t);

u16 func_02077d0c(void) {
    if (data_0211dd74.f8 == 0) {
        u32 seed = 0;
        u32 t[3];
        func_02077bd4(t, seed, sizeof(t));
        if (func_020d8af0(t) == 0) {
            seed += t[0] << 10;
            seed += t[1] << 3;
            seed += t[2];
        }
        data_0211dd74.f18 = seed;
        data_0211dd74.f1c = 0x5d588b65;
        data_0211dd74.f20 = 0x269ec3;
        data_0211dd74.f8 = 1;
    }
    data_0211dd74.f18 = data_0211dd74.f20 + data_0211dd74.f1c * data_0211dd74.f18;
    return ((data_0211dd74.f18 >> 16) * 0x7fff) >> 16;
}

#pragma thumb reset
