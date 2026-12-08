#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);
void func_020b0b84(u32 x);

void func_02099da8(s32 x) {
    if (func_020996c0()->unk34) {
        func_020996c0()->unk34(x, func_020996c0()->unk2C, func_020996c0()->unk38);
    }
    if (x == 0) {
        func_020b0b84(func_020996c0()->unk10);
    }
    func_020996c0()->unk2C = 0xff;
    func_020996c0()->unk48 = 0;
}

#pragma thumb reset
