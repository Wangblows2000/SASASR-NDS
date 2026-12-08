#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

s32 func_02094eb8(s32 type, u32 a, u32 b, u16 c, void *d, s32 e);
void func_02099ac8(void);

s32 func_02097010(void) {
    u32 tmp = 0;
    s32 r = 0;
    W32Obj *a;
    W32Obj *b;
    W32Obj *c;
    if (func_020996c0()->unk18 != 0 && func_020996c0()->unk5DC != 0 &&
        func_020996c0()->unk5DC != func_020996c0()->unk678) {
        a = func_020996c0();
        b = func_020996c0();
        c = func_020996c0();
        r = func_02094eb8(0xc, a->unk5DC, b->unk558, c->unk560, &tmp, 1);
        func_020996c0()->unk18 = 0;
        func_020996c0()->unk5DC = 0;
        func_02099ac8();
    }
    return r;
}

#pragma thumb reset
