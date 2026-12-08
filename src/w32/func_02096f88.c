#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void func_02094480(s32 a);
BOOL func_02097d54(void);
void func_020948a8(void);
s32 func_0208fd44(void *p);

void func_02096f88(void) {
    W32Obj *ctx;
    s32 e = 1;
    s32 f;
    s32 r;
    func_02094480(1);
    if (func_02097d54()) {
        return;
    }
    func_020948a8();
    if (func_020996c0()->unk680 == NULL && func_020996c0()->unk14 != 2) {
        e = 0;
    }
    f = func_020996c0()->unk680 == NULL;
    ctx = func_020996c0();
    r = func_0208fd44(func_020996c0()->unk680);
    ctx->cb(0, 1, f, e, r, func_020996c0()->cbArg);
    func_020996c0()->unk62A = 0;
}

#pragma thumb reset
