#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212033c;
u8 *func_02088fcc(void);
BOOL func_0206ef70(void);
void *func_02074570(void);
void func_020d5208(const void *src, void *dst, u32 n);
void func_0207c240(void);
void func_0208d0dc(s32 a);
void func_0208d388(s32 a, s32 b);
void func_0207f128(s32 a, s32 b);
void func_0207f11c(void (*cb)(void));
void func_02083a9c(void);
void func_0208753c(void);

void func_02087464(void) {
    u8 *p = func_02088fcc();
    if (!func_0206ef70()) {
        return;
    }
    func_020d5208(func_02074570(), p + 0xf0, 0xe);
    func_020d5208(func_02074570(), p + 0x1f0, 0xe);
    func_0207c240();
    func_0208d0dc(0);
    func_0208d388(0, 0x15);
    if (data_0212033c == 0) {
        func_0207f128(0, 1);
        func_0207f11c(func_02083a9c);
        return;
    }
    func_0207f128(0, 1);
    func_0207f11c(func_0208753c);
}

#pragma thumb reset
