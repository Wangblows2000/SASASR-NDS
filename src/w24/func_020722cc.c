#include <nitro/types.h>

#pragma thumb on

void func_020d5174(void *p, u32 v, u32 n);
void func_020bb3f0(void *p);

void func_020722cc(u8 *o) {
    func_020d5174(o + 0x1138, 0, 0xa0);
    *(u32 *)(o + 0x1180) = 0xb68;
    *(u32 *)(o + 0x1184) = *(u32 *)(o + 0x1a08);
    *(u32 *)(o + 0x118c) = 0x5ea;
    *(u32 *)(o + 0x1190) = *(u32 *)(o + 0x1a0c);
    func_020bb3f0(o + 0x1138);
}

#pragma thumb reset
