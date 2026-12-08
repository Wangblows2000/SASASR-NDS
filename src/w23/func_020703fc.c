#include <nitro/types.h>

#pragma thumb on

extern u8 data_020fe0ec[];
extern u8 data_020fe0f4[];
extern u32 data_020fab40[];
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64 a, u64 b);
s8 func_020708b8(s8 v);
u32 func_020706a4(u8 *o, u32 st);
void func_020b50a8(void *a, void *b, u32 c);

u32 func_020703fc(u8 *o) {
    u64 ms = func_020e7ef4((func_020d7dd8() - *(u64 *)(o + 0xcb0)) << 6, 0x82ea);
    if (ms >= *(u16 *)(o + 0xd22)) {
        o[0xd11] = func_020708b8((s8)o[0xd11]);
        if ((s8)o[0xd11] == -1) {
            return func_020706a4(o, 3);
        }
        *(u64 *)(o + 0xcb0) = func_020d7dd8();
        func_020b50a8(data_020fe0ec, data_020fe0f4, data_020fab40[(s8)o[0xd11]] | 0x200000);
    }
    return 3;
}

#pragma thumb reset
