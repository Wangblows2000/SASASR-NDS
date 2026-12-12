#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[6];
    u8 unk16;
    u8 unk17;
    u8 pad18[0xc];
    u32 unk24;
} UnkEnt_02096d38;

u8 *func_020996c0(void);
s32 func_02099e0c(void);
void func_020996cc(u32);
UnkEnt_02096d38 *func_020999a4(s32);
s32 func_02096c3c(void);
s32 func_02094eb8(s32, u32, u32, u16, void *, u32);
BOOL func_02096258(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

s32 func_02096d38(void) {
    u32 buf[16];
    UnkEnt_02096d38 self = *(UnkEnt_02096d38 *)(func_020996c0() + 0x554);
    UnkEnt_02096d38 *me = &self;
    UnkEnt_02096d38 *e;
    u8 idx;
    if (F8(0x620) < func_02099e0c() - 1) {
        idx = func_02099e0c() - 1 - F8(0x620);
        func_020996cc(0x10);
        e = func_020999a4(idx);
        buf[0] = e->unk0;
        buf[1] = idx;
        buf[2] = e->unk16;
        buf[3] = e->unk4;
        buf[4] = e->unkC;
        buf[5] = e->unk8;
        buf[6] = e->unkE;
        buf[7] = e->unk17;
        buf[8] = e->unk24;
    } else {
        F8(0x620) = 0;
        return func_02096c3c();
    }
    if (F32(0x61c) != 0x13) {
        func_02094eb8(8, me->unk0, me->unk4, me->unkC, buf, 9);
        if (func_02096258()) {
            return 0;
        }
        e = func_020999a4(idx);
        buf[0] = me->unk0;
        buf[1] = me->unk16;
        func_02094eb8(10, e->unk0, e->unk4, e->unkC, buf, 2);
        if (func_02096258()) {
            return 0;
        }
        F8(0x6d9) = 0;
    }
    return 0;
}

#pragma thumb reset
