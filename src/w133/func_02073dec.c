#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u64 f0[2];
    u16 f10;
    u16 f12;
} UnkStruct_02073dec;

extern u8 data_0211dd0c[];
extern u8 data_0211dd11[];
extern u8 data_0211dd16[];
extern u8 data_0211dd18[];
void func_020d5208(const void *src, void *dst, u32 n);

void func_02073dec(UnkStruct_02073dec *p) {
    func_020d5208(data_0211dd0c, &p->f0[0], 6);
    p->f0[0] &= 0x7ffffffffffULL;
    {
        u64 *q;
        func_020d5208(data_0211dd11, &p->f0[1], 6);
        q = &p->f0[1];
        *q = (*q >> 3) & 0x7ffffffffffULL;
    }
    func_020d5208(data_0211dd16, &p->f10, 2);
    p->f10 >>= 6;
    p->f10 &= 0x3ff;
    func_020d5208(data_0211dd18, &p->f12, 2);
}

#pragma thumb reset
