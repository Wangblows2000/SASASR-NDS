#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void *func_020b300c(u32 a, u32 b, u32 c, s32 d, s32 e, s32 f, s32 g, void *cb, s32 h);
void func_02097f80(void);
s32 func_02097da8(s32 res);
void func_020996cc(s32 a);
void func_02096278(u32 a, s32 b);
BOOL func_02096258(void);

void func_02098fec(void) {
    W32Obj *a;
    W32Obj *b;
    W32Obj *c;
    W32Obj *d;
    func_020996c0()->unk14 = 3;
    if (func_020996c0()->unk5E0 == NULL) {
        a = func_020996c0();
        b = func_020996c0();
        c = func_020996c0();
        d = func_020996c0();
        a->unk5E0 = func_020b300c(b->unk684, c->unk684, d->unk688, 0, 0x14, 1, 0, func_02097f80, 0);
    }
    if (func_020996c0()->unk5E0 == NULL && func_02097da8(5)) {
        return;
    }
    func_020996cc(3);
    func_02096278(func_020996c0()->unk554, 0);
    if (func_02096258()) {
        return;
    }
}

#pragma thumb reset
