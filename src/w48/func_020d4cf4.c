#include <nitro/types.h>

#pragma thumb on

s32 func_020d83fc(void);
void func_020d8410(s32 e);

void func_020d4cf4(u32 ch) {
    s32 e = func_020d83fc();
    vu32 *cnt = (vu32 *)(0x040000b8 + ch * 12);
    *cnt &= 0xc5ffffff;
    *cnt &= 0x7fffffff;
    *cnt;
    *cnt;
    if (ch == 0) {
        vu32 *reg = (vu32 *)(0x040000b0 + ch * 12);
        reg[0] = 0;
        reg[1] = 0;
        reg[2] = 0x81400001;
    }
    func_020d8410(e);
}

#pragma thumb reset
