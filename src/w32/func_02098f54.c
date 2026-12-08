#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u32 func_02098ed8(void);
W32Peer *func_02099978(void);
void func_020996cc(s32 a);
void func_020996f4(s32 a);
s32 func_02094480(s32 a);
s32 func_02097d54(s32 res);

void func_02098f54(BOOL flag) {
    s32 st;
    if (flag) {
        W32Obj *o = func_020996c0();
        o->unk790 = func_02098ed8();
        func_02099978()->unk16 = 0;
        func_020996c0()->unk7C4 = 1;
    }
    func_020996c0()->unk14 = 2;
    func_020996cc(0xd);
    func_020996f4(2);
    func_020996c0()->unk5DC = 0;
    func_020996c0()->unk18 = 0;
    if (func_020996c0()->unk15 == 0) {
        st = 3;
    } else if (func_020996c0()->unk15 == 1) {
        st = 4;
    } else {
        st = 6;
    }
    if (func_020996c0()->unk15 == 3) {
        func_020996c0()->unk15 = 2;
    }
    func_02097d54(func_02094480(st));
    func_020996c0()->unk67C = 0;
}

#pragma thumb reset
