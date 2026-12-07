#include <nitro/types.h>

#pragma thumb on

extern u32 data_027e018c;
void func_020d5208(const void *src, void *dst, u32 n);
u8 *func_02043154(u32 x);

void func_02042850(u8 *o, u8 *m)
{
    u8 idx = m[5];
    u8 b = m[6];
    u32 v;
    u32 t;
    func_020d5208(m + 7, &v, 4);
    t = v;
    v = t - *(u32 *)(func_02043154(data_027e018c) + idx * 0x50 + 0x198);
    *(vu32 *)0x02fffc3c;
    if (*(u32 *)(func_02043154(data_027e018c) + 0x408) == 0 ||
        v > *(u32 *)(func_02043154(data_027e018c) + 0x408)) {
        *(u32 *)(o + 0x40c) = v;
        *(u32 *)(o + 0x410) = b;
        *(u32 *)(o + 0x414) = idx;
    }
}

#pragma thumb reset
