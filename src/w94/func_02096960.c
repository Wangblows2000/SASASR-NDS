#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[0x18];
} UnkDesc_02096960;

typedef void (*UnkFn_02096960)(s32, s32, s32, s32, s32, u32);

u8 *func_020996c0(void);
BOOL func_02099df4(void);
void func_02096d38(void);
void func_02096c3c(void);
void func_020996cc(u32);
s32 func_02099bbc(void);
void func_02099d50(void);
void func_020996f4(u32);
void func_02097d2c(void);
BOOL func_02099afc(void *);
void func_02099784(void *);
s32 func_02094eb8(s32, u32, u32, u32, u32 *, s32);
void func_02099af0(void *);
BOOL func_02096258(s32);
void func_02096b80(void);
void func_020b0b84(u32);
s32 func_0208fd44(u32);
void func_02092300(void);
void func_02094480(s32);
BOOL func_02097d54(void);
void func_0209973c(void);
void func_020b322c(u32);

#define F64(o) (*(u64 *)(func_020996c0() + (o)))
#define F32(o) (*(u32 *)(func_020996c0() + (o)))
#define F8(o) (*(u8 *)(func_020996c0() + (o)))

void func_02096960(u32 a0) {
    switch (a0) {
    case 0:
        if (func_02099df4()) {
            func_02096d38();
        } else {
            func_02096c3c();
        }
        break;
    case 1:
        func_020996cc(1);
        if (F8(0x14) == 3) {
            F32(0x680) = F32(0x554);
        }
        break;
    case 2: {
        u32 v = 1;
        func_020996cc(1);
        if (func_02099bbc() == 1) {
            func_02099d50();
            break;
        }
        func_020996f4(v);
        F8(0x14) = 3;
        if (F8(0x15) == 0 || F8(0x15) == 1) {
            F8(0x18) = 1;
            F32(0x5dc) = F32(0x678);
        }
        func_02097d2c();
        if (!func_02099df4()) {
            break;
        }
        if (func_02099afc(func_020996c0() + 0x57c)) {
            u32 x;
            s32 r;
            u8 *w;
            UnkDesc_02096960 *d;
            w = func_020996c0() + 0x554;
            x = *(u32 *)w;
            func_02099784(w);
            *(UnkDesc_02096960 *)(func_020996c0() + 0x554) = *(UnkDesc_02096960 *)(func_020996c0() + 0x57c);
            d = (UnkDesc_02096960 *)(func_020996c0() + 0x554);
            r = func_02094eb8(9, d->unk0, d->unk4, d->unkC, &x, 1);
            func_02099af0(func_020996c0() + 0x57c);
            if (func_02096258(r)) {
                return;
            }
        }
        F8(0x62f) = 1;
        break;
    }
    case 3: {
        s32 flag;
        F8(0xd) = 1;
        flag = 1;
        func_02096b80();
        F32(0x798) = 0;
        func_020b0b84(F32(0x10));
        if (F32(0x680) != 0) {
            flag = 0;
        }
        ((UnkFn_02096960)F32(0x770))(0, 0, flag, 0, func_0208fd44(F32(0x680)), F32(0x774));
        func_02092300();
        if (F8(0x14) == 2) {
            func_02094480(-1);
            if (func_02097d54()) {
                return;
            }
            func_020996cc(0xd);
        } else {
            func_02094480(2);
            func_020996cc(1);
        }
        F32(0x680) = 0;
        F8(0x62a) = 0;
        func_0209973c();
        break;
    }
    }
    if (F32(0x5e0) != 0) {
        func_020b322c(F32(0x5e0));
        F64(0x5f0) = 0;
    }
}

#pragma thumb reset
