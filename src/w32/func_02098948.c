#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

BOOL func_0209195c(void);
BOOL func_02099df4(void);
void func_020996cc(s32 a);
s32 func_02094c8c(s32 a, u32 id, void *p);
s32 func_02097e9c(s32 res);

void func_02098948(u32 id) {
    W32Obj *o;
    if (!func_0209195c() && func_020996c0()->unk57C.unk0 != 0) {
        return;
    }
    if (func_020996c0()->unk61C == 1) {
        if (!func_02099df4()) {
            return;
        }
        func_020996cc(5);
    } else if (func_020996c0()->unk61C != 5 && func_020996c0()->unk61C != 0xe) {
        return;
    }
    if (id == func_020996c0()->unk5FC) {
        func_020996c0()->unk5F8++;
    } else {
        func_020996c0()->unk5F8 = 0;
        func_020996c0()->unk5FC = id;
    }
    o = func_020996c0();
    o->unk600 = 0;
    o->unk604 = 0;
    if (func_02097e9c(func_02094c8c(1, id, &func_020996c0()->unk554)) == 0) {
        func_020996c0()->unk6D8 = 0xff;
    }
}

#pragma thumb reset
