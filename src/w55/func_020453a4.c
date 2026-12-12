#include <nitro/types.h>
#include <w55/wlchild.h>

#pragma thumb on


extern u32 data_02108274;
extern u32 data_021151ec;
extern u8 data_02108268;
extern u8 data_021082a0;
extern u8 data_021082b0;
void func_0204323c(UnkStruct_wlchild *p, s32 kind, u32 a, u32 b, u32 c);
void func_020436e0(void *p, u32 a, u32 size);
void func_0203c910(u32 a, void *b, void *c, void *d, s32 e, s32 f);
void func_020d50b8(u32 val, void *dst, u32 n);
u32 func_02043694(u32 heap, u32 size, u32 align, u32 tag);

UnkStruct_wlchild *func_020453a4(UnkStruct_wlchild *p, u32 a, u32 b, u32 c) {
    u32 i;
    func_0204323c(p, 2, a, b, c);
    func_020436e0(p->sub, a, 0x2000);
    p->vt = (u32)&data_02108274;
    data_02117844 = p;
    func_0203c910(data_021151ec, &data_02108268, &data_021082a0, &data_021082b0, 1, 0);
    p->f31a8 = 0;
    p->f322c = 0;
    p->f3f08 = 0;
    p->f3f12 = 0;
    p->f3f13 = 0;
    p->f3f14 = 0;
    p->f3f15 = 0;
    p->f3f18 = 0;
    p->f3f19 = 0;
    p->f3f16 = 0;
    p->f3f0c = 1;
    func_020d50b8(0, p->buf, 0xc80);
    for (i = 0; i < 16; i++) {
        p->ptrs[i] = &p->buf[i];
    }
    p->f3ef0 = 0;
    p->f322c = 1;
    p->f31ac = func_02043694(p->f8, 0xf00, 0x20, 0x4a);
    p->f31b0 = func_02043694(p->f8, 0x400, 0x20, 0x4b);
    p->f31b4 = func_02043694(p->f8, 0x400, 0x20, 0x4c);
    p->f31b8 = func_02043694(p->f8, 0x400, 0x20, 0x4d);
    p->f3efc = func_02043694(p->f8, 0xc0, 0x20, 0x4e);
    p->f3f00 = *(vu32 *)0x02fffc3c;
    return p;
}

#pragma thumb reset
