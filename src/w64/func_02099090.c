#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
} UnkEnt_02099090;

u8 *func_020996c0(void);
BOOL func_0209195c(void);
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64, u64);
u32 func_02091898(void);
s32 func_02099778(void);
UnkEnt_02099090 *func_020999a4(s32);
UnkEnt_02099090 *func_02099978(void);
s32 func_02094eb8(s32, u32, u32, u16, void *, u32);
BOOL func_02096258(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))

s32 func_02099090(BOOL a0) {
    u32 buf[3];
    s32 i;
    u64 v;
    u8 *p;
    if (!func_0209195c()) {
        return 1;
    }
    if (F32(0x61c) == 0x13 || F32(0x61c) == 0x14) {
        return 1;
    }
    if (a0 || func_020e7ef4((func_020d7dd8() - *(u64 *)(func_020996c0() + 0x7a0)) << 6, 0x82ea) > 15000) {
        buf[0] = F32(0x678);
        buf[1] = func_02091898();
        buf[2] = F32(0x7c8);
        for (i = 0; i < func_02099778(); i++) {
            UnkEnt_02099090 *e = func_020999a4(i);
            if (e != func_02099978()) {
                func_02094eb8(0x83, e->unk0, e->unk4, e->unkC, buf, 3);
                if (func_02096258()) {
                    return -1;
                }
            }
        }
        v = func_020d7dd8();
        p = func_020996c0();
        *(u32 *)(p + 0x7a0) = (u32)v;
        *(u32 *)(p + 0x7a4) = (u32)(v >> 32);
    }
    return 1;
}

#pragma thumb reset
