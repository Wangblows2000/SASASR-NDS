#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Obj *func_020996c0(void);
u32 func_02091898(void);
void func_02099da8(s32 x);

void func_02099d74(void) {
    if (func_020996c0()->unk2C != 0xff) {
        if (func_020996c0()->unk2C == 1) {
            func_020996c0()->unk1C = func_02091898();
        } else {
            func_020996c0()->unk1C = 0;
        }
        func_02099da8(0);
    }
}

#pragma thumb reset
