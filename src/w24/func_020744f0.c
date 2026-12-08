#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0;
    u64 f8;
    u16 f10;
    u16 f12;
} UnkStruct_020744f0;

typedef struct {
    u8 pad0[0x11];
    u8 b11;
    u8 pad12[4];
    u8 b16;
    u8 b17;
} UnkStruct_0211dd00;

extern UnkStruct_0211dd00 data_0211dd00;
extern u8 data_0211dd0c[];
extern u8 data_0211dd12[];
extern u8 data_0211dd18[];
void func_020d5208(const void *src, void *dst, u32 n);

u8 *func_020744f0(const UnkStruct_020744f0 *p) {
    u64 t = (u64)p->f8;
    u8 *ret = data_0211dd0c;
    func_020d5208(p, ret, 5);
    data_0211dd00.b11 = ((p->f0 >> 40) & 7) | ((t & 0x1f) << 3);
    t >>= 5;
    func_020d5208(&t, data_0211dd12, 4);
    data_0211dd00.b16 = ((t >> 32) & 0x3f) | ((p->f10 & 3) << 6);
    data_0211dd00.b17 = p->f10 >> 2;
    func_020d5208(&p->f12, data_0211dd18, 2);
    return ret;
}

#pragma thumb reset
