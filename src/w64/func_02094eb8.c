#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[9];
    u8 unk9;
    u8 padA[0x94 - 0xa];
} UnkSt_02094eb8;

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[8];
    u8 unk16;
} UnkEnt_02094eb8;

u8 *func_020996c0(void);
BOOL func_02094e90(void);
UnkEnt_02094eb8 *func_020999c4(u32);
void func_02094fec(UnkSt_02094eb8 *, s32, void *, u32);
u32 func_02091814(void);
void func_0209a884(u32, u8, UnkSt_02094eb8 *, u32, u32);
BOOL func_020a35f0(u32, u32);
s32 func_020754c8(void *, u32, char *, u32);
s32 func_020950a8(u32, s32, u32, char *);
s32 func_02095054(s32, u32, u16, void *, u32);
u64 func_020d7dd8(void);
void func_020d5088(void *, void *, u32);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))

s32 func_02094eb8(s32 a0, u32 a1, u32 a2, u16 a3, void *s0, u32 s1) {
    UnkSt_02094eb8 st;
    char buf[0x200];
    s32 ret;
    if (func_02094e90()) {
        UnkEnt_02094eb8 *e = func_020999c4(a1);
        func_02094fec(&st, a0, s0, s1);
        func_0209a884(func_02091814(), e->unk16, &st, st.unk9 + 0x14, 0);
        ret = 0;
    } else if (func_020a35f0(F32(0), a1)) {
        s32 n = 0;
        if (s0 != NULL && s1 != 0) {
            n = func_020754c8(s0, s1 * 4, buf, 0x200);
        }
        buf[n] = 0;
        ret = func_020950a8(F32(0), a0, a1, buf);
    } else {
        if (a2 == 0) {
            UnkEnt_02094eb8 *e = func_020999c4(a1);
            a2 = e->unk4;
            a3 = e->unkC;
        }
        ret = func_02095054(a0, a2, a3, s0, s1);
    }
    if (a0 == 2 || a0 == 6 || (u8)(a0 + 0xf8) <= 1) {
        u64 v;
        *(u8 *)(func_020996c0() + 0x6d8) = a0;
        *(u16 *)(func_020996c0() + 0x6da) = a3;
        F32(0x6dc) = a2;
        F32(0x760) = a1;
        F32(0x764) = s1;
        v = func_020d7dd8();
        *(u64 *)(func_020996c0() + 0x768) = v;
        if (s0 != NULL && s1 != 0) {
            func_020d5088(s0, func_020996c0() + 0x6e0, s1 * 4);
        }
    }
    return ret;
}

#pragma thumb reset
