#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

u64 func_020d7dd8(void);

void func_020993ec(u32 a, u32 b, u32 c) {
    W32Obj *o;
    u64 t;
    func_020996c0()->unk30 = 0;
    func_020996c0()->unk2C = a;
    func_020996c0()->unk34 = b;
    func_020996c0()->unk38 = c;
    o = func_020996c0();
    o->unk20 = 0;
    o->unk24 = 0;
    t = func_020d7dd8();
    *(u64 *)func_020996c0()->unk3C = t;
    func_020996c0()->unk48 = 1;
}

#pragma thumb reset
