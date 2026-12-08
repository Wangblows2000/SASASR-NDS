#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void func_02096774(s32 a, s32 mode);

void func_02096844(s32 a) {
    s32 mode = 2;
    if ((func_020996c0()->unk15 == 0 || func_020996c0()->unk15 == 1) && func_020996c0()->unkD == 0) {
        mode = 1;
    }
    func_02096774(a, mode);
}

#pragma thumb reset
