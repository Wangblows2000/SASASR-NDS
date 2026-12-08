#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void func_020993ec(u32 a, u32 b, u32 c);
s32 func_02092588(void);
void func_02099da8(s32 a);
void func_02099534(u32 a);

BOOL func_020994c0(void) {
    W32Obj *x;
    W32Obj *y;
    W32Obj *z;
    u32 v;
    s32 r;
    if (func_020996c0()->unk48 == 0) {
        return FALSE;
    }
    if (func_020996c0()->unk44 != 0) {
        x = func_020996c0();
        y = func_020996c0();
        z = func_020996c0();
        func_020993ec(x->unk2C, y->unk34, z->unk38);
        func_020996c0()->unk44 = 0;
    }
    v = func_020996c0()->unk2C;
    if (v == 0xff) {
        return FALSE;
    }
    r = func_02092588();
    if ((v != 0 && r != 0) || (v == 0 && r == 0)) {
        func_02099da8(0);
        return TRUE;
    }
    func_02099534(v);
    return TRUE;
}

#pragma thumb reset
