#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

void func_02094580(s32 a);

void func_020947f8(u8 a, u8 b, W32ConnCb cb, u32 arg) {
    func_02094580(0);
    func_020996c0()->unk14 = a;
    func_020996c0()->unk17 = b;
    func_020996c0()->cb = cb;
    func_020996c0()->cbArg = arg;
    func_020996c0()->unk5F9 = 0;
    func_020996c0()->unk2C = 0xff;
    func_020996c0()->unk30 = 0;
    func_020996c0()->unk16 = 0;
    func_020996c0()->unk7A8 = 1;
    func_020996c0()->unk7AC = 0;
    func_020996c0()->unk17 = b;
    func_020996c0()->unk1C = 0;
    func_020996c0()->unk28 = 0;
    {
        W32Obj *o = func_020996c0();
        o->unk20 = 0;
        o->unk24 = 0;
    }
    func_020996c0()->unk48 = 0;
    func_020996c0()->unk7C4 = 1;
    {
        W32Obj *o = func_020996c0();
        o->unk7CC = 0;
        o->unk7D0 = 0;
    }
    func_020996c0()->unk634 = 0;
}

#pragma thumb reset
