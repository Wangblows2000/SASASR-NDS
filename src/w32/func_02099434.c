#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL func_02075744(void);
s32 func_02099718(void);
s32 func_020918f8(void);
void func_020993ec(u32 a, u32 b, u32 c);

BOOL func_02099434(u32 a, u32 b, u32 c) {
    if (func_02075744() || func_020996c0() == NULL || !func_02099718() ||
        (func_020918f8() != 4 && func_020918f8() != 5) || !func_02099718() ||
        (func_020996c0()->unk61C != 0xd && func_020996c0()->unk61C != 1) || b == 0 ||
        func_020996c0()->unkD == 0) {
        return FALSE;
    }
    if (func_020996c0()->unk48 != 0) {
        return FALSE;
    }
    if (a != func_020996c0()->unk2C) {
        func_020993ec(a, b, c);
    }
    return TRUE;
}

#pragma thumb reset
