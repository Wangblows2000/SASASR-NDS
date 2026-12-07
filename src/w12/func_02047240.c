#include <nitro/types.h>

#pragma thumb on

u8 *func_020434d8(void *, u32, u32);
void func_020d5208(const void *, void *, u32);
void func_02043520(void *, u8 *, u32);

void func_02047240(void *o, const void *src, u32 size, u32 x) {
    u8 *p;
    size = (size + 1) & ~1;
    p = func_020434d8(o, 7, size);
    func_020d5208(src, p + 4, size);
    func_02043520(o, p, x);
}

#pragma thumb reset
