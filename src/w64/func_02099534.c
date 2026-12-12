#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[8];
    u8 unk16;
} UnkEnt_02099534;

u8 *func_020996c0(void);
s32 func_02099718(void);
UnkEnt_02099534 *func_02099978(void);
UnkEnt_02099534 *func_020999a4(s32);
BOOL func_0209918c(u32, u32, u32);
u64 func_020d7dd8(void);
u64 func_020e7ef4(u64, u64);
s32 func_02094eb8(s32, u32, u32, u16, void *, u32);
BOOL func_02096258(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

BOOL func_02099534(u32 a0) {
    u32 buf[4];
    u64 now;
    if (func_02099718() == 2) {
        return func_0209918c(func_02099978()->unk16, a0, 0);
    }
    if (F32(0x61c) != 1) {
        return TRUE;
    }
    if (F8(0x30) != 0) {
        u8 *p;
        u8 *q;
        now = func_020d7dd8();
        p = func_020996c0();
        q = func_020996c0();
        if (func_020e7ef4((now - *(u64 *)(p + 0x20)) << 6, 0x82ea) < *(u64 *)(q + 0x7cc)) {
            return TRUE;
        }
    }
    if (func_020e7ef4((func_020d7dd8() - *(u64 *)(func_020996c0() + 0x20)) << 6, 0x82ea) > 3000) {
        UnkEnt_02099534 *me = func_02099978();
        UnkEnt_02099534 *e = func_020999a4(0);
        buf[0] = F32(0x678);
        buf[1] = 0;
        buf[2] = a0;
        buf[3] = me->unk16;
        func_02094eb8(0x82, e->unk0, e->unk4, e->unkC, buf, 4);
        if (func_02096258()) {
            return FALSE;
        }
        now = func_020d7dd8();
        *(u64 *)(func_020996c0() + 0x20) = now;
        *(u64 *)(func_020996c0() + 0x7cc) = 3000;
    }
    return TRUE;
}

#pragma thumb reset
