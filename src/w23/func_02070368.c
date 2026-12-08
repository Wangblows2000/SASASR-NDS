#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fe0ec[];
extern u8 data_020fe0f4[];
extern u32 data_020fab40[];
u64 func_020d7dd8(void);
s8 func_02070850(s32 a);
void func_020b50a8(void *a, void *b, u32 c);

u32 func_02070368(u8 *o) {
    *(u64 *)(o + 0xcb0) = func_020d7dd8();
    o[0xd11] = func_02070850(0);
    *(u64 *)(o + 0xcb0) = func_020d7dd8();
    func_020b50a8(data_020fe0ec, data_020fe0f4, data_020fab40[(s8)o[0xd11]] | 0x200000);
    return 3;
}

#pragma thumb reset
