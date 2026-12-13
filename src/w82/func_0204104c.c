#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4;
    void *f8;
} UnkStruct_0204104c;

extern void *data_02118ba8;
extern void *data_027e018c;

void func_0205ed30(void *p);
void func_0205f060(void *p);
void func_020373a8(void);
s32 func_02042fb8(void *p);
void *func_02042fb4(void *p);
void func_02045df8(void *p, s32 a);
void func_02041034(void);
void func_020d6360(u32 mask, void *handler);
u32 func_020d649c(u32 mask);
void func_020ce360(void);
void func_020cfe70(void);
void func_020cfe80(void);
void func_020cfe20(void);
void func_020cfe10(void);
void func_020cfe90(void);
void func_020cfea0(void);
void func_020cfcac(s32 a);
void func_020ce3d0(s32 a, s32 b, s32 c);
void func_020ce41c(s32 a);
void func_020ce430(vu16 *reg, s32 brightness);
void func_020d5a54(const void *src, void *dst);
void *func_020cedbc(void);
void *func_020cec28(void);
void func_020ce394(void);
s32 func_020daa74(void);
BOOL func_020daa50(s32 a);
void func_020d8488(void);
void func_020c65a8(void *p);
void func_020da6fc(s32 a, s32 b, s32 c);
void func_020d6df0(void);
void func_020da5e8(void);

static inline u16 EnableIrq_0204104c(void) {
    u16 prev = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    return prev;
}

static inline u16 PadRead_0204104c(void) {
    u16 v = (u16)(((*(vu16 *)0x04000130 | *(vu16 *)0x02ffffa8) ^ 0x2fff) & 0x2fff);
    return (u16)(v & ~((v & 0x40) << 1) & ~((v & 0x20) >> 1));
}

void func_0204104c(UnkStruct_0204104c *arg) {
    u16 prev;
    u16 cur;
    u16 trig;
    BOOL slept;

    if (data_02118ba8 != NULL) {
        func_0205ed30(data_02118ba8);
        func_0205f060(data_02118ba8);
    }
    func_020373a8();
    if (func_02042fb8(data_027e018c)) {
        func_02045df8(func_02042fb4(data_027e018c), 0);
    }
    func_020d6360(1, func_02041034);
    func_020d649c(1);
    EnableIrq_0204104c();
    func_020ce360();
    *(vu32 *)0x04001000 &= ~0x10000;
    func_020cfe70();
    func_020cfe80();
    func_020cfe20();
    func_020cfe10();
    func_020cfe90();
    func_020cfea0();
    func_020cfcac(0x80);
    *(vu16 *)0x04000304 &= ~0x8000;
    func_020ce3d0(1, 0, 1);
    *(vu16 *)0x04000050 = 0;
    *(vu32 *)0x04000000 &= ~0x1f00;
    func_020ce41c(0);
    *(vu16 *)0x04001008 &= ~3;
    *(vu16 *)0x04001008 &= 0xffbf;
    *(vu16 *)0x04001050 = 0;
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | 0x100;
    func_020ce430((vu16 *)0x0400106c, 0);
    *(vu16 *)0x04001008 = (u16)((*(vu16 *)0x04001008 & 0x43) | 4);
    func_020d5a54(arg->f0, (void *)0x05000400);
    func_020d5a54(arg->f4, func_020cedbc());
    func_020d5a54(arg->f8, func_020cec28());
    func_020ce394();
    *(vu32 *)0x04001000 |= 0x10000;
    slept = FALSE;
    prev = PadRead_0204104c();
    do {
        cur = PadRead_0204104c();
        trig = (u16)(~prev & cur);
        prev = cur;
        if (slept) {
            slept = FALSE;
            if (func_020daa74() == 0) {
                if (!func_020daa50(1)) {
                    do {
                        func_020d8488();
                    } while (!func_020daa50(1));
                }
                func_020ce394();
            }
        }
        if (data_02118ba8 != NULL) {
            func_020c65a8(data_02118ba8);
        }
        if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
            func_020da6fc(4, 0, 0);
            slept = TRUE;
        }
        func_020d6df0();
    } while (!(trig & 1));
    func_020da5e8();
}

#pragma thumb reset
