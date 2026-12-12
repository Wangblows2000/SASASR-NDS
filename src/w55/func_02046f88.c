#include <nitro/types.h>
#include <w55/wlhost.h>

#pragma thumb on

extern u32 data_021082bc;
void func_0204323c(UnkStruct_wlhost *p, s32 kind, u32 a, u32 b, u32 c);
void func_020436e0(void *p, u32 a, u32 size);
u32 func_02043694(u32 heap, u32 size, u32 align, u32 tag);

UnkStruct_wlhost *func_02046f88(UnkStruct_wlhost *p, u32 a, u32 b, u32 c) {
    func_0204323c(p, 1, a, b, c);
    func_020436e0(p->sub, a, 0x2000);
    p->vt = (u32)&data_021082bc;
    data_02117848 = p;
    p->f31a8 = 0;
    p->f31d0 = 0;
    p->f31d1 = 0;
    p->f31d2 = 0;
    p->f31d3 = 1;
    p->f31d4 = 0;
    p->f31d5 = 0;
    p->f31d6 = 0;
    p->f31b8 = 0;
    p->f31bc = func_02043694(p->f8, 0x400, 0x20, 0x4f);
    p->f31c0 = func_02043694(p->f8, 0x400, 0x20, 0x50);
    p->f31c4 = func_02043694(p->f8, 0xf00, 0x20, 0x51);
    p->f31c8 = func_02043694(p->f8, 0x70, 0x20, 0x52);
    p->f31cc = func_02043694(p->f8, 0x40, 0x20, 0x53);
    p->f31dc = 0;
    p->f31d7 = 1;
    p->f31d8 = 0;
    return p;
}

#pragma thumb reset
