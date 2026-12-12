#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x16];
    u8 unk16;
} UnkEnt_02096c3c;

u8 *func_020996c0(void);
void func_020996cc(u32);
s32 func_02099bbc(void);
s32 func_02099778(void);
u64 func_020d7dd8(void);
void func_020b0b84(u32);
UnkEnt_02096c3c *func_020999a4(s32);
void func_02097410(u8, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

s32 func_02096c3c(void) {
    s32 i;
    s32 ret = 0;
    if (F32(0x5a4) != 0 || F32(0x5a8) == 0xf) {
        F8(0x18) = 0;
        F32(0x5dc) = 0;
        func_020996cc(1);
        func_02099bbc();
        return 0;
    }
    F8(0x18) = 0;
    F32(0x5dc) = 0;
    if (F8(0xd) == 0 && func_02099778() == 1) {
        u64 v = func_020d7dd8();
        u8 *p = func_020996c0();
        *(u32 *)(p + 0x7a0) = (u32)v;
        *(u32 *)(p + 0x7a4) = (u32)(v >> 32);
    }
    func_020b0b84(F32(0x10));
    if (F8(0x14) == 2) {
        F32(0x680) = F32(0x554);
    }
    func_020996cc(0x13);
    F32(0x650) = 0;
    for (i = 1; i < func_02099778(); i++) {
        func_02097410(func_020999a4(i)->unk16, 2);
    }
    func_02097410(F8(0x56a), 2);
    if (F8(0x14) != 2) {
        ret = 1;
    }
    return ret;
}

#pragma thumb reset
