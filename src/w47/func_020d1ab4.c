#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

void func_020d48a0(u8 *p, u8 *work);
void func_020d29a4(u32 cmd, u32 arg, u8 *work);

void func_020d1ab4(u8 v, u32 arg) {
    u8 tmp[5];
    tmp[0] = v;
    func_020d48a0(tmp, data_02129600);
    func_020d29a4(6, arg, data_02129600);
}

#pragma thumb reset
