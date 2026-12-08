#include <nitro/types.h>

extern u32 data_02129a7c;
extern u16 data_02129a80[];
u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
u32 func_020d85d0(u32 x);

#pragma thumb on

void func_020d85f8(u32 mask, u16 id) {
    u32 enabled = func_020d83fc();
    u32 bits = (mask & data_02129a7c) & 0x1ff;
    for (;;) {
        s32 bit = 31 - func_020d85d0(bits);
        u32 m;
        if (bit < 0) {
            break;
        }
        m = ~(1 << bit);
        bits &= m;
        if (id == data_02129a80[bit]) {
            data_02129a80[bit] = 0;
            data_02129a7c &= m;
        }
    }
    func_020d8410(enabled);
}

#pragma thumb reset
