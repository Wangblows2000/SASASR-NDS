#include <nitro/types.h>

#pragma thumb on

u8 *func_020996c0(void);
u32 func_020ad76c(u32);
u32 func_020ad75c(u32);
s32 func_020b0784(void *, u32, u32, u32, u32, u32, u32, void *, void *, void *, void *, void *, void *, u32);
void func_020b0c00(u32);
void func_02097e10(s32);
void func_020b09a0(u32, void *);
void func_020b0950(u32, void *);
void func_020b0978(u32, void *);
void func_02099ee8(void);
void func_020b0b84(u32);
void func_02098788(void);
void func_0209889c(void);
void func_020988a0(void);
void func_020988a4(void);
void func_02098920(void);
void func_02098924(void);
void func_0209892c(void);
void func_02098948(void);
void func_02098a70(void);

#define F32(o) (*(u32 *)(func_020996c0() + (o)))

s32 func_02092758(void) {
    s32 i;
    s32 rc;
    if (F32(0x10) != 0) {
        return 0;
    }
    for (i = 0; i < 1; i++) {
        rc = func_020b0784(func_020996c0() + 0x10, func_020ad76c(**(u32 **)(func_020996c0() + 4)),
                           func_020ad75c(**(u32 **)(func_020996c0() + 4)), F32(0x684), F32(0x688), 1, 1,
                           func_02098788, func_0209889c, func_020988a0, func_020988a4, func_02098920,
                           func_02098924, 0);
        if (rc == 0) {
            break;
        }
        func_020b0c00(F32(0x10));
        F32(0x10) = 0;
        if (rc != 3 || i == 0) {
            func_02097e10(rc);
            return rc;
        }
    }
    F32(0x5d8) = 0;
    *(u16 *)(func_020996c0() + 0x5d4) = 0;
    func_020b09a0(F32(0x10), func_0209892c);
    func_020b0950(F32(0x10), func_02098948);
    func_020b0978(F32(0x10), func_02098a70);
    func_02099ee8();
    func_020b0b84(F32(0x10));
    return rc;
}

#pragma thumb reset
