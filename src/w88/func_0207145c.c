#include <nitro/types.h>
#include <w24/mod.h>

#define CTX_P(o) (*(u8 **)(W24_CTX + (o)))

s32 func_020d6d1c(void *t);
void func_020d6cf4(void *t);
void func_020d72bc(void *m);
void func_020d72f8(void *m);
void func_020d6ec8(u32 v);
u64 func_020d7dd8(void);
void func_02071a0c(s32 code);
s32 func_02071654(void);
void func_02072610(void *p);
s32 func_020713a4(s32 flag);

#pragma thumb on
void func_0207145c(void) {
    s32 retry = 0;
    s32 flag;
    u64 t0;
restart:
    if (W24_U32(CTX_P(0x1314), 0x1be0) != 0 && func_020d6d1c(CTX_P(0x1314) + 0x1b74) == 0) {
        func_020d6cf4(CTX_P(0x1314) + 0x1b74);
    }
    if (W24_S32(CTX_P(0x1314), 0x1020) != 8) {
        W24_U32(W24_CTX, 0x1008) = 0x4e84;
        if (W24_S32(CTX_P(0x1314), 0x1020) == 7) {
            func_02071a0c(0x14);
            return;
        }
        if (retry > 2) {
            if (W24_S32(CTX_P(0x1314), 0x1020) == 2) {
                func_02071a0c(9);
                return;
            }
            if (W24_S32(CTX_P(0x1314), 0x1020) == 3) {
                func_02071a0c(0xb);
                return;
            }
            func_02071a0c(0xd);
            return;
        }
        retry++;
        flag = 1;
    } else {
        s32 r = func_02071654();
        switch (r) {
        case 0x15:
            func_02071a0c(0x15);
            return;
        case 0x10:
            if (retry > 2) {
                func_02071a0c(0x10);
                return;
            }
            retry++;
            flag = 0;
            break;
        case 0x11:
            func_02071a0c(r);
            return;
        default:
            if (retry >= 2) {
                func_02071a0c(r);
                return;
            }
            retry++;
            flag = 1;
            break;
        }
    }
    t0 = func_020d7dd8();
    while (((func_020d7dd8() - t0) * 64) / 0x82ea < 5000) {
        func_020d72bc(W24_CTX + 0x13d8);
        if (W24_S32(W24_CTX, 0x13f0) == 1) {
            W24_U32(W24_CTX, 0x1008) = 0x4e84;
            func_020d72f8(W24_CTX + 0x13d8);
            func_02071a0c(0x14);
            return;
        }
        func_020d72f8(W24_CTX + 0x13d8);
        func_020d6ec8(5000);
    }
    func_02072610(CTX_P(0x1314));
    func_020d72bc(W24_CTX + 0x13d8);
    W24_S32(W24_CTX, 0x1004) = func_020713a4(flag);
    if (W24_S32(W24_CTX, 0x1004) != 0) {
        W24_U32(W24_CTX, 0x1008) = 0x4e84;
        func_020d72f8(W24_CTX + 0x13d8);
        return;
    }
    func_020d72f8(W24_CTX + 0x13d8);
    goto restart;
}
#pragma thumb reset
