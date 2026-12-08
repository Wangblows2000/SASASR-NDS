#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL func_02099adc(void);
s32 func_02094eb8(s32 type, u32 a, u32 b, u16 c, s32 d, s32 e);

s32 func_02096720(void) {
    W32Obj *a;
    W32Obj *b;
    W32Obj *c;
    s32 r;
    if (!func_02099adc()) {
        return 0;
    }
    a = func_020996c0();
    b = func_020996c0();
    c = func_020996c0();
    r = func_02094eb8(5, a->unk554, b->unk558, c->unk560, 0, 0);
    func_020996c0()->unk67C = 0;
    return r;
}

#pragma thumb reset
