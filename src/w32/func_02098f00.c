#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void func_02098f00(u32 a, const u8 *src, u32 c) {
    u8 *d;
    func_020996c0()->unk7B8 = a;
    if (src != NULL) {
        d = func_020996c0()->unk7BC.b;
        d[0] = src[0];
        d[1] = src[1];
        d[2] = src[2];
        d[3] = src[3];
    } else {
        d = func_020996c0()->unk7BC.b;
        d[0] = 0;
        d[1] = 0;
        d[2] = 0;
        d[3] = 0;
    }
    func_020996c0()->unk7C0 = c;
}

#pragma thumb reset
